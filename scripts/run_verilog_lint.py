#!/usr/bin/env python3
"""Runs iverilog and Verilator lint on the .v files dumped by CI tests."""
import os
import re
import shutil
import subprocess
import sys
import tempfile

# Top Builder maps NC rows to empty named-pin connections (.port ()) by spec
# (README: NC/constant -> .port () / .port (1'b0)). Verilator flags those as
# PINCONNECTEMPTY; the emitted connection is intentional, so waive only it.
TOP_VERILATOR_WAIVERS = ["-Wno-PINCONNECTEMPTY"]
# TB generator skeletons intentionally declare DUT outputs/inputs that the
# skeleton does not drive yet; only those unused warnings are waived.
TB_VERILATOR_WAIVERS = ["-Wno-UNUSEDSIGNAL", "-Wno-UNUSEDPARAM",
                        "-Wno-DECLFILENAME"]
# Stub Gen constants leave the original inputs unread by design; only that
# unused-input warning is waived.
STUB_VERILATOR_WAIVERS = ["-Wno-UNUSEDSIGNAL", "-Wno-DECLFILENAME"]


def run_cmd(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, timeout=180)


def tool_version(cmd):
    res = run_cmd(cmd)
    out = (res.stdout + res.stderr).strip().splitlines()
    return out[0] if out else "(no version output)"


def has_warning(text):
    for line in text.splitlines():
        low = line.lower()
        if "%warning" in low or "warning:" in low:
            return True
    return False


def check(label, cmd, failures):
    res = run_cmd(cmd)
    text = (res.stdout + res.stderr).strip()
    print("$ " + " ".join(cmd))
    if text:
        print(text)
    if res.returncode != 0:
        failures.append(label + ": exit code %d" % res.returncode)
        print("[FAIL] %s (exit %d)" % (label, res.returncode))
        return
    if has_warning(text):
        failures.append(label + ": warning emitted")
        print("[FAIL] %s (warning emitted)" % label)
        return
    print("[PASS] " + label)


def require_targets(label, count, failures):
    """빈 검사 초록불 방지: 덤프 대상이 0개면 실패로 처리한다."""
    if count == 0:
        failures.append("%s: lint 대상 0개" % label)
        print("[FAIL] %s (대상 0개)" % label)
        return False
    return True


def inject_params(text, top, params):
    decl = "#(" + ", ".join("parameter %s = 8" % p for p in params) + ")"
    pattern = r"(?m)^module\s+" + re.escape(top) + r"\s*\("
    new_text, count = re.subn(
        pattern, "module " + top + " " + decl + " (", text, count=1)
    return new_text if count == 1 else None


def lint_top(root, failures):
    top_root = os.path.join(root, "top")
    if not os.path.isdir(top_root):
        failures.append("top: 덤프 폴더 없음 (%s)" % top_root)
        return
    scenarios = sorted(os.listdir(top_root))
    print("\n== Top Builder generated scenarios: %d ==" % len(scenarios))
    require_targets("top", len(scenarios), failures)
    for scenario in scenarios:
        src_dir = os.path.join(top_root, scenario)
        top_path = os.path.join(src_dir, scenario + ".v")
        if not os.path.isfile(top_path):
            failures.append("top/%s: missing %s.v" % (scenario, scenario))
            continue
        params = []
        params_path = os.path.join(src_dir, "params.txt")
        if os.path.isfile(params_path):
            params = [ln.strip() for ln in open(params_path, encoding="utf-8")
                      if ln.strip()]
        stubs = sorted(n for n in os.listdir(src_dir)
                       if n.endswith(".v") and n != scenario + ".v")
        tmp = tempfile.mkdtemp(prefix="verilog-lint-")
        try:
            text = open(top_path, encoding="utf-8").read()
            if params:
                print("\n[note] %s: Top Builder keeps [%s...] expressions raw "
                      "by design (README). For lint only, parameter "
                      "declarations (%s = 8) are injected."
                      % (scenario, params[0], ", ".join(params)))
                text = inject_params(text, scenario, params)
                if text is None:
                    failures.append("top/%s: cannot inject parameters"
                                    % scenario)
                    continue
            ltop = os.path.join(tmp, scenario + ".v")
            open(ltop, "w", encoding="utf-8").write(text)
            lfiles = [ltop]
            for stub in stubs:
                dst = os.path.join(tmp, stub)
                shutil.copyfile(os.path.join(src_dir, stub), dst)
                lfiles.append(dst)
            print("\n-- %s (+ stubs: %s)" % (top_path, ", ".join(stubs)))
            check("top/%s iverilog" % scenario,
                  ["iverilog", "-g2001", "-Wall", "-tnull", "-s", scenario] +
                  lfiles, failures)
            check("top/%s verilator" % scenario,
                  ["verilator", "--lint-only", "-Wall"] +
                  TOP_VERILATOR_WAIVERS +
                  ["--top-module", scenario] + lfiles, failures)
        finally:
            shutil.rmtree(tmp, ignore_errors=True)


def lint_tb(root, failures):
    tb_root = os.path.join(root, "tb")
    if not os.path.isdir(tb_root):
        failures.append("tb: 덤프 폴더 없음 (%s)" % tb_root)
        return
    names = sorted(n for n in os.listdir(tb_root) if n.endswith(".v"))
    tops = [n for n in names if n.startswith("tb_")]
    print("\n== TB Generator testbenches: %d ==" % len(tops))
    require_targets("tb", len(tops), failures)
    for name in tops:
        module = name[:-2]
        files = [os.path.join(tb_root, n) for n in names]
        print("\n-- %s" % os.path.join(tb_root, name))
        check("tb/%s iverilog" % name,
              ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module] + files,
              failures)
        check("tb/%s verilator" % name,
              ["verilator", "--lint-only", "--timing", "-Wall"] +
              TB_VERILATOR_WAIVERS +
              ["--top-module", module] + files, failures)


def first_module(path):
    m = re.search(r"(?m)^module\s+([A-Za-z_]\w*)", open(path,
                  encoding="utf-8").read())
    return m.group(1) if m else None


def lint_stub(root, failures):
    stub_root = os.path.join(root, "stub")
    if not os.path.isdir(stub_root):
        failures.append("stub: 덤프 폴더 없음 (%s)" % stub_root)
        return
    names = sorted(n for n in os.listdir(stub_root) if n.endswith(".v"))
    print("\n== Stub Gen generated modules: %d ==" % len(names))
    require_targets("stub", len(names), failures)
    for name in names:
        path = os.path.join(stub_root, name)
        module = first_module(path)
        if module is None:
            failures.append("stub/%s: no module found" % name)
            continue
        print("\n-- %s (top=%s)" % (path, module))
        check("stub/%s iverilog" % name,
              ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module, path],
              failures)
        check("stub/%s verilator" % name,
              ["verilator", "--lint-only", "-Wall"] +
              STUB_VERILATOR_WAIVERS + ["--top-module", module, path],
              failures)


def main():
    if len(sys.argv) != 2:
        print("usage: run_verilog_lint.py <dump-dir>")
        return 2
    root = os.path.abspath(sys.argv[1])
    print("iverilog: " + tool_version(["iverilog", "-V"]))
    print("verilator: " + tool_version(["verilator", "--version"]))
    print("Top Verilator waivers: " + " ".join(TOP_VERILATOR_WAIVERS))
    print("Stub Verilator waivers: " + " ".join(STUB_VERILATOR_WAIVERS))
    failures = []
    lint_top(root, failures)
    lint_tb(root, failures)
    lint_stub(root, failures)
    print("\n== SUMMARY ==")
    if failures:
        for f in failures:
            print("[FAIL] " + f)
        print("LINT FAILED: %d problem(s)" % len(failures))
        return 1
    print("ALL VERILOG LINT CHECKS PASSED")
    return 0


if __name__ == "__main__":
    sys.exit(main())
