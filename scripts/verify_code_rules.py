#!/usr/bin/env python3
"""통합 정적 검증: 줄 수(150), 80칸, if 중첩, CMake 등록, 금지 토큰, 충돌."""
import json
import os
import re
import statistics
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# 기능 단위 통합을 허용하는 파일당 줄 수 상한(120~150줄, 권장 150줄).
MAX_LINES = 150
CODE_EXT = (".h", ".hpp", ".cpp", ".qml")
SKIP_DIRS = {"third_party", "build", ".git"}
BANNED_TOKENS = (
    "Qt6::Network",
    "QtNetwork",
    "QNetwork",
    "api.anthropic",
    "openai.com",
)
REQUIRED_TARGETS = (
    "vpe_core",
    "vpe_cli",
    "vpe_tests",
    "apb_core",
    "apb_tests",
    "apb_demux_core",
    "apb_demux_backend",
    "apb_demux_tests",
    "apb_demux_ui",
    "vpe_backend",
    "apb_backend",
    "top_core",
    "top_backend",
    "top_tests",
    "tb_core",
    "tb_backend",
    "tb_tests",
    "mem_core",
    "mem_backend",
    "mem_tests",
    "hier_core",
    "hier_backend",
    "hier_tests",
    "st_core",
    "st_backend",
    "st_tests",
    "vpe_ui",
    "apb_ui",
    "top_ui",
    "tb_ui",
    "mem_ui",
    "hier_ui",
    "st_ui",
    "toolbox_shared",
    "verilog_toolbox",
)


def walk_files(suffixes=None, names=None):
    out = []
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = sorted(d for d in dn if d not in SKIP_DIRS)
        for f in sorted(fn):
            ok_suffix = suffixes is not None and f.endswith(suffixes)
            ok_name = names is not None and f in names
            if ok_suffix or ok_name:
                out.append(os.path.join(dp, f))
    return sorted(out)


def rel(path):
    return os.path.relpath(path, ROOT).replace(os.sep, "/")


def walk_code_files():
    return walk_files(suffixes=CODE_EXT)


def strip_comments_and_strings(text):
    out = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
            continue
        c = text[i]
        if c == '"' or c == "'":
            q = c
            i += 1
            while i < n:
                if text[i] == "\\":
                    i += 2
                    continue
                if text[i] == q or text[i] == "\n":
                    i += 1
                    break
                i += 1
            out.append(" str ")
            continue
        out.append(c)
        i += 1
    return "".join(out)


def tokenize(text):
    return re.findall(r"[A-Za-z_$][A-Za-z0-9_$]*|[{}();]", text)


def nested_if_hits(text):
    toks = tokenize(strip_comments_and_strings(text))
    stack = []
    pending = None
    prev = ""
    hits = []
    for t in toks:
        if t == "if":
            if prev == "else":
                pending = None
            else:
                if pending == "if" or "if" in stack:
                    hits.append("if")
                pending = "if"
        elif t == "{":
            stack.append(pending if pending else "other")
            pending = None
        elif t == "}":
            if stack:
                stack.pop()
            pending = None
        elif t == ";":
            pending = None
        prev = t if t not in "{}();" else ""
    return hits


def cmake_refs():
    refs = {}
    for p in walk_files(names=("CMakeLists.txt",)):
        text = open(p, encoding="utf-8").read()
        for m in re.finditer(r'"([^"]+\.(?:cpp|h|hpp|qml))"', text):
            full = os.path.normpath(os.path.join(os.path.dirname(p), m.group(1)))
            refs.setdefault(full, []).append(p)
    return refs


def layout_violations(files):
    bad = []
    for p in files:
        r = rel(p)
        parts = r.split("/")
        ok = False
        if parts[0] == "shell":
            ok = (len(parts) == 2 and parts[1] != "main.cpp") or (
                r == "shell/main.cpp") or (
                len(parts) == 3 and parts[1] == "qml" and p.endswith(".qml"))
        elif parts[0] == "shared":
            ok = len(parts) == 2
        elif parts[0] == "tools" and len(parts) >= 4:
            area = parts[2]
            if area == "core":
                ok = len(parts) == 5
            elif area == "ui":
                ok = len(parts) == 5 and parts[3] in ("backend", "qml")
            elif area == "cli":
                ok = len(parts) == 4
            elif area == "tests":
                ok = len(parts) == 4
        if not ok:
            bad.append(r)
    return bad


def banned_token_hits():
    hits = []
    targets = walk_code_files() + walk_files(names=("CMakeLists.txt",))
    for p in targets:
        text = open(p, encoding="utf-8").read()
        for token in BANNED_TOKENS:
            if token in text:
                hits.append((rel(p), token))
    return hits


def gitignore_check():
    path = os.path.join(ROOT, ".gitignore")
    if not os.path.isfile(path):
        return False, ["missing .gitignore"]
    lines = [ln.strip() for ln in open(path, encoding="utf-8").read().splitlines()]
    problems = []
    if "/core" not in lines:
        problems.append("no /core line")
    if "core.[0-9]*" not in lines:
        problems.append("no core.[0-9]* line")
    if "core" in lines:
        problems.append("bare core line ignores tools/*/core/")
    return not problems, problems


def cmake_list_var(text, var):
    m = re.search(r"set\(\s*%s\b(.*?)\n\)" % re.escape(var), text, re.S)
    if not m:
        return []
    return re.findall(r'"([^"]+)"', m.group(1))


def qml_module_blocks():
    """qt_add_qml_module(...) 호출을 (target, uri, dir, qml_names, body)로 돌려준다."""
    blocks = []
    for p in walk_files(names=("CMakeLists.txt",)):
        text = open(p, encoding="utf-8").read()
        for m in re.finditer(r"qt_add_qml_module\(\s*([A-Za-z_]\w*)", text):
            tail = text[m.end():]
            end = tail.find("\n)")
            body = tail[:end] if end >= 0 else tail
            um = re.search(r"\bURI\s+([A-Za-z_][\w.]*)", body)
            if not um:
                continue
            fm = re.search(r"\bQML_FILES\s+([^\n]+)", body)
            names = []
            if fm:
                for tok in fm.group(1).split():
                    vm = re.match(r"^\$\{(\w+)\}$", tok)
                    if vm:
                        names += [os.path.basename(x)
                                  for x in cmake_list_var(text, vm.group(1))]
                    else:
                        names.append(os.path.basename(tok.strip('"')))
            blocks.append((m.group(1), um.group(1), os.path.dirname(p),
                           names, body))
    return blocks


def registry_url_check(blocks):
    problems = []
    uris = {}
    by_uri = {}
    for target, uri, d, names, body in blocks:
        uris.setdefault(uri, []).append(d)
        by_uri.setdefault(uri, set()).update(names)
    for uri, dirs in uris.items():
        if len(dirs) > 1:
            problems.append("duplicate URI %s: %s" % (uri, dirs))
    main_cpp = os.path.join(ROOT, "shell", "main.cpp")
    text = open(main_cpp, encoding="utf-8").read() if os.path.isfile(main_cpp) else ""
    setup_cpp = os.path.join(ROOT, "shell", "ToolSetup.cpp")
    if os.path.isfile(setup_cpp):
        text += "\n" + open(setup_cpp, encoding="utf-8").read()
    urls = re.findall(r'"(qrc:/qt/qml/([\w.]+)/([\w.-]+\.qml))"', text)
    if not urls:
        problems.append("no qrc tool URL registered in shell/main.cpp")
    for full, uri, fname in urls:
        if uri not in by_uri:
            problems.append("URL URI not declared: %s" % full)
            continue
        if fname not in by_uri[uri]:
            problems.append("URL qml not in module QML_FILES: %s" % full)
    return problems, urls


def qml_plugin_check(blocks):
    """정적 QML 모듈은 RESOURCE_PREFIX /qt/qml + 플러그인 타깃 링크가 필수다."""
    problems = []
    main_cpp = os.path.join(ROOT, "shell", "main.cpp")
    main_text = open(main_cpp, encoding="utf-8").read() if os.path.isfile(main_cpp) else ""
    imported = set(re.findall(
        r"Q_IMPORT_QML_PLUGIN\(\s*([A-Za-z_]\w*)\s*\)", main_text))
    shell_cmake = os.path.join(ROOT, "shell", "CMakeLists.txt")
    shell_text = open(shell_cmake, encoding="utf-8").read() if os.path.isfile(shell_cmake) else ""
    link_blocks = re.findall(
        r"target_link_libraries\(\s*verilog_toolbox\b(.*?)\n\)",
        shell_text, re.S)
    link_text = "\n".join(link_blocks)
    for target, uri, d, names, body in blocks:
        if not re.search(r"\bRESOURCE_PREFIX\s+/qt/qml\b", body):
            problems.append("RESOURCE_PREFIX /qt/qml missing: %s (%s)" % (target, uri))
        cm_path = os.path.join(ROOT, d, "CMakeLists.txt") if d else ""
        cm = open(cm_path, encoding="utf-8").read() if cm_path and os.path.isfile(cm_path) else ""
        is_static = re.search(
            r"(?:add_library|qt_add_library)\(\s*%s\s+STATIC\b" % re.escape(target),
            cm) is not None
        if not is_static:
            continue
        plugin = target + "plugin"
        cls = re.sub(r"[^A-Za-z0-9]", "_", uri) + "Plugin"
        linked = re.search(r"\b%s\b" % re.escape(plugin), link_text) is not None
        if not linked:
            problems.append("static QML plugin not linked: %s (%s)" % (plugin, uri))
        if re.search(r"\b%s\b" % re.escape(target), link_text):
            problems.append("backing target linked directly too: %s (%s)" %
                            (target, uri))
        if imported and cls not in imported:
            problems.append("Q_IMPORT_QML_PLUGIN class mismatch: %s (%s)" % (uri, cls))
    for cls in sorted(imported):
        expected = {re.sub(r"[^A-Za-z0-9]", "_", uri) + "Plugin"
                    for _, uri, _, _, _ in blocks}
        if cls not in expected:
            problems.append("Q_IMPORT_QML_PLUGIN unknown class: %s" % cls)
    return problems


def cmake_link_check():
    declared = set()
    links = []
    for p in walk_files(names=("CMakeLists.txt",)):
        text = open(p, encoding="utf-8").read()
        declared.update(re.findall(
            r"(?:qt_add_executable|qt_add_library|add_executable|add_library)"
            r"\(\s*([A-Za-z_]\w*)", text))
        for m in re.finditer(
                r"target_link_libraries\(\s*([A-Za-z_]\w*)([^)]*)\)",
                text, re.S):
            for tok in m.group(2).split():
                if tok in ("PRIVATE", "PUBLIC", "INTERFACE"):
                    continue
                links.append((rel(p), m.group(1), tok.strip('"')))
    allowed = declared | {d + "plugin" for d in declared} | {
        "Qt6::Core", "Qt6::Quick", "Qt6::QuickControls2", "Qt6::QuickDialogs2",
        "GTest::gtest", "GTest::gtest_main", "gtest", "gtest_main",
        "Qt6::Svg", "Qt6::Gui", "Qt6::Test", "slang", "slang::slang",
        "xlsxwriter", "OpenXLSX",
        "OpenXLSX::OpenXLSX", "toolbox_shared"}
    problems = ["%s: %s links unknown target %s" % (f, owner, dep)
                for f, owner, dep in links
                if dep not in allowed and not dep.startswith("$")]
    return problems, len(links)


def include_check():
    roots = {
        "shell": ["shell", "shared", "tools/port_extractor/core",
                  "tools/port_extractor/ui", "tools/apb_reg_generator/core",
                  "tools/apb_reg_generator/ui",
                  "tools/apb_demux_gen/core", "tools/apb_demux_gen/ui",
                  "tools/top_builder/core",
                  "tools/top_builder/ui", "tools/tb_generator/core",
                  "tools/tb_generator/ui", "tools/mem_wrapper/core",
                  "tools/mem_wrapper/ui", "tools/hierarchy_extractor/core",
                  "tools/hierarchy_extractor/ui",
                  "tools/signal_tracer/core", "tools/signal_tracer/ui"],
        "vpe": ["tools/port_extractor/core", "tools/port_extractor",
                "tools/port_extractor/ui", "tools/port_extractor/cli",
                "tools/signal_tracer/ui", "tools/hierarchy_extractor/ui",
                "shared"],
        "apb": ["tools/apb_reg_generator/core", "tools/apb_reg_generator",
                "tools/apb_reg_generator/ui", "shared"],
        "adg": ["tools/apb_demux_gen/core", "tools/apb_demux_gen",
                "tools/apb_demux_gen/ui", "tools/apb_demux_gen/tests",
                "shared"],
        "top": ["tools/top_builder/core", "tools/top_builder",
                "tools/top_builder/ui", "tools/top_builder/tests",
                "shared"],
        "tb": ["tools/tb_generator/core", "tools/tb_generator",
               "tools/tb_generator/ui", "tools/tb_generator/tests",
               "tools/port_extractor/core", "shared"],
        "mem": ["tools/mem_wrapper/core", "tools/mem_wrapper",
                "tools/mem_wrapper/ui", "tools/mem_wrapper/tests", "shared"],
        "hier": ["tools/hierarchy_extractor/core", "tools/hierarchy_extractor",
                 "tools/hierarchy_extractor/ui",
                 "tools/hierarchy_extractor/tests", "shared"],
        "st": ["tools/signal_tracer/core", "tools/signal_tracer",
               "tools/signal_tracer/ui", "tools/signal_tracer/tests",
               "tools/hierarchy_extractor/core",
               "tools/hierarchy_extractor/ui",
               "tools/port_extractor/ui", "shared"],
    }
    problems = []
    total = 0
    for p in walk_code_files():
        if not p.endswith((".cpp", ".h", ".hpp")):
            continue
        r = rel(p)
        key = "vpe" if r.startswith("tools/port_extractor/") else (
            "apb" if r.startswith("tools/apb_reg_generator/") else (
                "adg" if r.startswith("tools/apb_demux_gen/") else (
                    "top" if r.startswith("tools/top_builder/") else (
                    "tb" if r.startswith("tools/tb_generator/") else (
                    "mem" if r.startswith("tools/mem_wrapper/") else (
                    "hier" if r.startswith("tools/hierarchy_extractor/") else (
                    "st" if r.startswith("tools/signal_tracer/")
                    else "shell")))))))
        text = open(p, encoding="utf-8").read()
        for i, line in enumerate(text.splitlines(), 1):
            m = re.match(r'\s*#\s*include\s*"([^"]+)"', line)
            if not m:
                continue
            total += 1
            inc = m.group(1)
            cand = os.path.normpath(os.path.join(os.path.dirname(p), inc))
            if os.path.isfile(cand):
                continue
            if any(os.path.isfile(os.path.join(ROOT, r2, inc))
                   for r2 in roots[key]):
                continue
            problems.append("%s:%d include not found: %s" % (r, i, inc))
    return problems, total


def qml_theme_check(blocks):
    problems = []
    for target, uri, d, names, body in blocks:
        if not d:
            continue
        qdir = os.path.join(ROOT, d, "qml")
        if not os.path.isdir(qdir):
            continue
        theme = os.path.join(qdir, "Theme.qml")
        if os.path.isfile(theme):
            t = open(theme, encoding="utf-8").read()
            props = set(re.findall(r"readonly property \w+ (\w+)", t))
            for f in sorted(x for x in os.listdir(qdir) if x.endswith(".qml")):
                fp = os.path.join(qdir, f)
                text = open(fp, encoding="utf-8").read()
                for m in re.finditer(r"\bTheme\.(\w+)", text):
                    if m.group(1) not in props:
                        problems.append("%s uses undefined Theme.%s" %
                                        (rel(fp), m.group(1)))
                uses_layout = re.search(
                    r"\b(RowLayout|ColumnLayout|GridLayout)\b|\bLayout\.", text)
                if uses_layout and "import QtQuick.Layouts" not in text:
                    problems.append("%s uses Layouts without QtQuick.Layouts import"
                                    % rel(fp))
            cm = os.path.join(ROOT, d, "CMakeLists.txt")
            ctext = open(cm, encoding="utf-8").read() if os.path.isfile(cm) else ""
            if "qml/Theme.qml" in ctext and \
                    "QT_QML_SINGLETON_TYPE TRUE" not in ctext:
                problems.append("Theme.qml singleton missing: %s" % rel(qdir))
        on_disk = {f for f in os.listdir(qdir) if f.endswith(".qml")}
        listed = set(names)
        if on_disk != listed:
            problems.append("%s QML_FILES mismatch: missing=%s extra=%s" %
                            (target, sorted(on_disk - listed),
                             sorted(listed - on_disk)))
    return problems


def toolhost_check():
    problems = []
    path = os.path.join(ROOT, "shell", "qml", "ToolHost.qml")
    if not os.path.isfile(path):
        return ["ToolHost.qml missing"]
    text = open(path, encoding="utf-8").read()
    if "source: modelData.qmlUrl" not in text:
        problems.append("ToolHost Loader source must be modelData.qmlUrl")
    if "Loader.Error" not in text:
        problems.append("ToolHost does not handle Loader.Error")
    return problems


def expected_fixture_check():
    ex_dir = os.path.join(ROOT, "tools/port_extractor/tests/expected")
    fx_dir = os.path.join(ROOT, "tools/port_extractor/tests/fixtures")
    if not os.path.isdir(ex_dir) or not os.path.isdir(fx_dir):
        return ["expected/fixtures dir missing"], 0
    stems = {os.path.splitext(f)[0] for f in os.listdir(fx_dir)}
    ex = sorted(f for f in os.listdir(ex_dir) if f.endswith(".json"))
    problems = ["expected without fixture: %s" % f for f in ex
                if os.path.splitext(f)[0] not in stems]
    return problems, len(ex)


def gitattributes_check():
    path = os.path.join(ROOT, ".gitattributes")
    if not os.path.isfile(path):
        return ["missing .gitattributes"]
    lines = [ln.strip() for ln in open(path, encoding="utf-8").read().splitlines()]
    return [] if "*.pdf binary" in lines else ["*.pdf binary rule missing"]


def context_property_check():
    props = {}
    for p in walk_code_files():
        if not p.endswith((".cpp", ".h")):
            continue
        text = open(p, encoding="utf-8").read()
        for m in re.finditer(r'setContextProperty\(\s*"([^"]+)"', text):
            props.setdefault(m.group(1), []).append(rel(p))
    problems = []
    for name, where in props.items():
        if len(where) > 1:
            problems.append("duplicate context property %s: %s" % (name, where))
        if name.strip().lower() in ("app", "controller"):
            problems.append("generic context property name: %s" % name)
    if "toolRegistry" not in props:
        problems.append("toolRegistry context property missing")
    for name in ("portExtractor", "apbReg", "apbDiffer", "apbDemux",
                 "topBuilder", "tbController", "memWrapper",
                 "hierExtractor", "signalTracer",
                 "toolRegistry", "toolboxMeta"):
        if name not in props:
            problems.append("QML context property missing: %s" % name)
    for p in walk_files(suffixes=(".qml",)):
        text = open(p, encoding="utf-8").read()
        for ln in text.splitlines():
            if re.search(r"(?<![A-Za-z0-9_])app\.", ln):
                problems.append("QML uses bare app.: %s" % rel(p))
                break
    return problems, sorted(props)


def target_names():
    names = {}
    pat = (r"(?:qt_add_executable|qt_add_library|"
           r"add_executable|add_library)\(\s*([A-Za-z_]\w*)")
    for p in walk_files(names=("CMakeLists.txt",)):
        text = open(p, encoding="utf-8").read()
        for m in re.finditer(pat, text):
            names.setdefault(m.group(1), []).append(rel(p))
    return names


def global_symbols(root_dir):
    """헤더의 파일 범위(네임스페이스·클래스 밖) 클래스/함수 이름만 모은다."""
    names = set()
    skip_fns = ("if", "for", "while", "switch", "return", "sizeof")
    for dp, dn, fn in os.walk(root_dir):
        dn[:] = sorted(d for d in dn if d not in SKIP_DIRS)
        for f in sorted(fn):
            if not f.endswith(".h"):
                continue
            raw = open(os.path.join(dp, f), encoding="utf-8").read()
            clean = strip_comments_and_strings(raw).splitlines()
            depth = 0
            for line, cline in zip(raw.splitlines(), clean):
                inside = depth > 0
                is_ns = re.match(r"^\s*namespace\b", line) is not None
                if not inside and not is_ns:
                    m = re.match(r"^\s*(?:class|struct)\s+([A-Za-z_]\w*)", line)
                    if m:
                        names.add(m.group(1))
                    fm = re.match(
                        r"^\s*[A-Za-z_][\w:<>,*& ]*\s+([A-Za-z_]\w*)\s*\(",
                        line)
                    if fm and fm.group(1) not in skip_fns:
                        names.add(fm.group(1))
                depth += cline.count("{") - cline.count("}")
                depth = max(depth, 0)
    return names


def window_root_check():
    problems = []
    windows = []
    for p in walk_files(suffixes=(".qml",)):
        text = open(p, encoding="utf-8").read()
        if re.search(r"^\s*(ApplicationWindow|Window)\s*\{", text, re.M):
            windows.append(rel(p))
    if len(windows) != 1 or windows[0] != "shell/qml/Main.qml":
        problems.append("window root QML must be only shell/qml/Main.qml: %s" % windows)
    return problems


def main():
    files = walk_code_files()
    counts = []
    over80 = []
    over150 = []
    buckets = {"<=60": 0, "61-90": 0, "91-120": 0, "121-150": 0,
               ">150": 0}
    if_hits = []
    for p in files:
        text = open(p, encoding="utf-8").read()
        lines = text.split("\n")
        if lines and lines[-1] == "":
            lines = lines[:-1]
        n = len(lines)
        counts.append(n)
        r = rel(p)
        if n <= 60:
            buckets["<=60"] += 1
        elif n <= 90:
            buckets["61-90"] += 1
        elif n <= 120:
            buckets["91-120"] += 1
        elif n <= MAX_LINES:
            buckets["121-150"] += 1
        else:
            buckets[">150"] += 1
            over150.append((r, n))
        for idx, line in enumerate(lines, 1):
            if len(line) > 80:
                over80.append((r, idx, len(line)))
        hits = nested_if_hits(text)
        if hits:
            if_hits.append((r, len(hits)))

    print("== 코드 파일 줄 수 분포 (총 %d개: .h/.hpp/.cpp/.qml) ==" % len(files))
    for k, v in buckets.items():
        print("  %-6s : %d" % (k, v))
    print("  중앙값 %.1f, 최소 %d, 최대 %d, 합계 %d줄" % (
        statistics.median(counts), min(counts), max(counts), sum(counts)))
    print("  %d줄 초과: %d건 %s" % (MAX_LINES, len(over150), over150[:10]))

    print("\n== 80칸 초과 줄 ==")
    print("  %d건 %s" % (len(over80), over80[:15]))

    print("\n== if 중첩 의심 ==")
    print("  %d건 %s" % (len(if_hits), if_hits[:10]))

    print("\n== expected JSON 유효성 ==")
    ex_dir = os.path.join(ROOT, "tools/port_extractor/tests/expected")
    bad_json = []
    names = sorted(os.listdir(ex_dir)) if os.path.isdir(ex_dir) else []
    for name in names:
        if not name.endswith(".json"):
            continue
        try:
            json.load(open(os.path.join(ex_dir, name), encoding="utf-8"))
        except Exception as exc:  # noqa: BLE001
            bad_json.append((name, str(exc)))
    print("  %d개 중 유효 %d, 오류 %d %s" % (
        len(names), len(names) - len(bad_json), len(bad_json), bad_json[:5]))

    print("\n== CMakeLists 소스 등록 일치 ==")
    refs = cmake_refs()
    missing_on_disk = sorted(k for k in refs if not os.path.exists(k))
    code_files = [p for p in files if os.path.normpath(p) not in refs]
    print("  CMake 참조 %d개 중 디스크 누락: %d %s" % (
        len(refs), len(missing_on_disk), [rel(x) for x in missing_on_disk][:10]))
    print("  디스크 코드 파일 중 미등록: %d %s" % (
        len(code_files), [rel(x) for x in code_files][:10]))

    print("\n== 폴더 구조 ==")
    layout_bad = layout_violations(files)
    print("  위반: %d건 %s" % (len(layout_bad), layout_bad[:10]))

    print("\n== 금지 네트워크/외부 전송 토큰 ==")
    banned = banned_token_hits()
    print("  검출: %d건 %s" % (len(banned), banned[:10]))

    print("\n== .github/workflows CI 워크플로 ==")
    wf = os.path.join(ROOT, ".github", "workflows")
    wf_files = sorted(
        f for f in os.listdir(wf)
        if f.endswith((".yml", ".yaml"))) if os.path.isdir(wf) else []
    print("  워크플로 %d개: %s" % (len(wf_files), wf_files))

    print("\n== .gitignore /core 규칙 ==")
    gi_ok, gi_problems = gitignore_check()
    print("  %s %s" % ("OK" if gi_ok else "FAIL", gi_problems))

    print("\n== QML 모듈 URI / 등록 도구 URL ==")
    blocks = qml_module_blocks()
    uri_problems, urls = registry_url_check(blocks)
    uris = [b[1] for b in blocks]
    print("  URI %d개: %s" % (len(set(uris)), sorted(set(uris))))
    print("  도구 URL %d개: %s" % (len(urls), [u[0] for u in urls]))
    print("  문제: %d건 %s" % (len(uri_problems), uri_problems[:10]))

    print("\n== 정적 QML 플러그인 / RESOURCE_PREFIX ==")
    plugin_problems = qml_plugin_check(blocks)
    print("  문제: %d건 %s" % (len(plugin_problems), plugin_problems[:10]))

    print("\n== QML Theme 속성 / 싱글턴 / ToolHost 로더 ==")
    theme_problems = qml_theme_check(blocks) + toolhost_check()
    print("  문제: %d건 %s" % (len(theme_problems), theme_problems[:10]))

    print("\n== C++ #include 상대경로 해석 ==")
    inc_problems, inc_total = include_check()
    print("  인용 include %d개, 해석 실패 %d건 %s" % (
        inc_total, len(inc_problems), inc_problems[:10]))

    print("\n== expected JSON ↔ fixture 짝 ==")
    exp_problems, exp_count = expected_fixture_check()
    print("  expected %d개, 문제 %d건 %s" % (
        exp_count, len(exp_problems), exp_problems[:10]))

    print("\n== .gitattributes (PDF binary) ==")
    ga_problems = gitattributes_check()
    print("  문제: %d건 %s" % (len(ga_problems), ga_problems[:10]))

    print("\n== CMake 타깃 링크 그래프 ==")
    link_problems, link_total = cmake_link_check()
    print("  링크 항목 %d개, 미선언 타깃 %d건 %s" % (
        link_total, len(link_problems), link_problems[:10]))

    print("\n== Context Property 이름 ==")
    ctx_problems, props = context_property_check()
    print("  %s" % props)
    print("  문제: %d건 %s" % (len(ctx_problems), ctx_problems[:10]))

    print("\n== CMake 타깃 이름 충돌 ==")
    targets = target_names()
    dup_targets = sorted(n for n, w in targets.items() if len(w) > 1)
    missing_targets = [t for t in REQUIRED_TARGETS if t not in targets]
    print("  선언 %d개, 중복 %d건 %s" % (len(targets), len(dup_targets), dup_targets))
    print("  필수 타깃 누락: %d건 %s" % (len(missing_targets), missing_targets))

    print("\n== 도구 간 전역 심볼 충돌 ==")
    vpe_syms = global_symbols(os.path.join(ROOT, "tools", "port_extractor"))
    apb_syms = global_symbols(os.path.join(ROOT, "tools", "apb_reg_generator"))
    adg_syms = global_symbols(os.path.join(ROOT, "tools", "apb_demux_gen"))
    top_syms = global_symbols(os.path.join(ROOT, "tools", "top_builder"))
    tb_syms = global_symbols(os.path.join(ROOT, "tools", "tb_generator"))
    mem_syms = global_symbols(os.path.join(ROOT, "tools", "mem_wrapper"))
    hier_syms = global_symbols(os.path.join(ROOT, "tools",
                                            "hierarchy_extractor"))
    st_syms = global_symbols(os.path.join(ROOT, "tools", "signal_tracer"))
    all_syms = [vpe_syms, apb_syms, adg_syms, top_syms, tb_syms, mem_syms,
                hier_syms, st_syms]
    shared_syms = set()
    for a in range(len(all_syms)):
        for b in range(a + 1, len(all_syms)):
            shared_syms |= all_syms[a] & all_syms[b]
    shared_syms = sorted(shared_syms)
    print("  vpe 전역 %d개, apb 전역 %d개, adg 전역 %d개, top 전역 %d개, "
          "tb 전역 %d개, mem 전역 %d개, "
          "hier 전역 %d개, st 전역 %d개, 겹침 %d건 %s" % (
              len(vpe_syms), len(apb_syms), len(adg_syms), len(top_syms),
              len(tb_syms),
              len(mem_syms), len(hier_syms), len(st_syms),
              len(shared_syms), shared_syms[:10]))

    print("\n== 창(Window) 루트 QML 단일성 ==")
    win_problems = window_root_check()
    print("  문제: %d건 %s" % (len(win_problems), win_problems[:10]))

    ok = (not over150 and not over80 and not if_hits and not bad_json
          and not missing_on_disk and not code_files and not layout_bad
          and not banned and gi_ok and not uri_problems
          and not ctx_problems and not dup_targets and not missing_targets
          and not shared_syms and not win_problems and not plugin_problems
          and not theme_problems and not inc_problems and not exp_problems
          and not ga_problems and not link_problems)
    print("\n결과:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
