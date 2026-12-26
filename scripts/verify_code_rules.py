#!/usr/bin/env python3
"""통합 정적 검증: 줄 수, 80칸, if 중첩, CMake 등록, 금지 토큰, 충돌."""
import json
import os
import re
import statistics
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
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
    "vpe_backend",
    "apb_backend",
    "vpe_ui",
    "apb_ui",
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


def qml_module_blocks():
    """qt_add_qml_module(...) 호출을 (target, uri, dir) 목록으로 돌려준다."""
    blocks = []
    for p in walk_files(names=("CMakeLists.txt",)):
        text = open(p, encoding="utf-8").read()
        for m in re.finditer(r"qt_add_qml_module\(\s*([A-Za-z_]\w*)", text):
            tail = text[m.end():]
            end = tail.find("\n)")
            body = tail[:end] if end >= 0 else tail
            um = re.search(r"\bURI\s+([A-Za-z_][\w.]*)", body)
            if um:
                blocks.append((m.group(1), um.group(1), os.path.dirname(p)))
    return blocks


def registry_url_check(blocks):
    problems = []
    uris = {}
    for target, uri, d in blocks:
        uris.setdefault(uri, []).append(d)
    for uri, dirs in uris.items():
        if len(dirs) > 1:
            problems.append("duplicate URI %s: %s" % (uri, dirs))
    qml_names = {}
    for p in walk_files(suffixes=(".qml",)):
        qml_names.setdefault(os.path.basename(p), []).append(rel(p))
    main_cpp = os.path.join(ROOT, "shell", "main.cpp")
    text = open(main_cpp, encoding="utf-8").read() if os.path.isfile(main_cpp) else ""
    urls = re.findall(r'"(qrc:/qt/qml/([\w.]+)/([\w.-]+\.qml))"', text)
    if not urls:
        problems.append("no qrc tool URL registered in shell/main.cpp")
    for full, uri, fname in urls:
        if uri not in uris:
            problems.append("URL URI not declared: %s" % full)
            continue
        if fname not in qml_names:
            problems.append("URL qml file missing: %s" % full)
    return problems, urls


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
    over90 = []
    buckets = {"<=60": 0, "61-70": 0, "71-80": 0, "81-90": 0, ">90": 0}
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
        elif n <= 70:
            buckets["61-70"] += 1
        elif n <= 80:
            buckets["71-80"] += 1
        elif n <= 90:
            buckets["81-90"] += 1
        else:
            buckets[">90"] += 1
            over90.append((r, n))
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
    print("  90줄 초과: %d건 %s" % (len(over90), over90[:10]))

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

    print("\n== .github/workflows 미포함 ==")
    wf = os.path.join(ROOT, ".github", "workflows")
    wf_exists = os.path.isdir(wf)
    print("  .github/workflows 존재: %s" % ("예(위반)" if wf_exists else "아니오(OK)"))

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

    print("\n== 두 도구 간 전역 심볼 충돌 ==")
    vpe_syms = global_symbols(os.path.join(ROOT, "tools", "port_extractor"))
    apb_syms = global_symbols(os.path.join(ROOT, "tools", "apb_reg_generator"))
    shared_syms = sorted(vpe_syms & apb_syms)
    print("  vpe 전역 %d개, apb 전역 %d개, 겹침 %d건 %s" % (
        len(vpe_syms), len(apb_syms), len(shared_syms), shared_syms[:10]))

    print("\n== 창(Window) 루트 QML 단일성 ==")
    win_problems = window_root_check()
    print("  문제: %d건 %s" % (len(win_problems), win_problems[:10]))

    ok = (not over90 and not over80 and not if_hits and not bad_json
          and not missing_on_disk and not code_files and not layout_bad
          and not banned and not wf_exists and gi_ok and not uri_problems
          and not ctx_problems and not dup_targets and not missing_targets
          and not shared_syms and not win_problems)
    print("\n결과:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
