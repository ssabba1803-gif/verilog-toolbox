#!/usr/bin/env python3
"""Runs iverilog and Verilator lint on the .v files dumped by CI tests."""
import os
import re
import shutil
import subprocess
import sys
import tempfile

# APB RTL exposes REG_* probe wires that are intentionally not read inside
# the module, and read-only maps do not use the fixed APB PWDATA/PSTRB ports.
# Both are produced by design, so only UNUSEDSIGNAL is waived for APB files.
APB_VERILATOR_WAIVERS = ["-Wno-UNUSEDSIGNAL"]
# Top Builder maps NC rows to empty named-pin connections (.port ()) by spec
# (README: NC/constant -> .port () / .port (1'b0)). Verilator flags those as
# PINCONNECTEMPTY; the emitted connection is intentional, so waive only it.
TOP_VERILATOR_WAIVERS = ["-Wno-PINCONNECTEMPTY"]
# TB generator skeletons intentionally declare DUT outputs/inputs that the
# skeleton does not drive yet; only those unused warnings are waived.
TB_VERILATOR_WAIVERS = ["-Wno-UNUSEDSIGNAL", "-Wno-UNUSEDPARAM",
                        "-Wno-DECLFILENAME"]
# Bypass modules intentionally leave unused inputs/params (only assigned
# outputs are driven); waive just those two unused warnings.
BYPASS_VERILATOR_WAIVERS = ["-Wno-UNUSEDSIGNAL", "-Wno-UNUSEDPARAM"]
# Memory wrapper FPGA_MEM dumps add a stub IP module after the wrapper; only
# stub-internal warnings (unused stub inputs, undriven stub outputs, file name)
# are waived. The wrapper itself is linted clean in mem/ without waivers.
MEM_FPGA_VERILATOR_WAIVERS = ["-Wno-DECLFILENAME", "-Wno-UNUSEDSIGNAL",
                              "-Wno-UNDRIVEN"]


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


def lint_apb(root, failures):
    apb_dir = os.path.join(root, "apb")
    names = sorted(n for n in os.listdir(apb_dir) if n.endswith(".v"))
    print("== APB Reg Generator generated files: %d ==" % len(names))
    for name in names:
        path = os.path.join(apb_dir, name)
        module = name[:-2]
        print("\n-- %s" % path)
        check("apb/%s iverilog" % name,
              ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module, path],
              failures)
        check("apb/%s verilator" % name,
              ["verilator", "--lint-only", "-Wall"] + APB_VERILATOR_WAIVERS +
              ["--top-module", module, path], failures)


def inject_params(text, top, params):
    decl = "#(" + ", ".join("parameter %s = 8" % p for p in params) + ")"
    pattern = r"(?m)^module\s+" + re.escape(top) + r"\s*\("
    new_text, count = re.subn(
        pattern, "module " + top + " " + decl + " (", text, count=1)
    return new_text if count == 1 else None


def lint_top(root, failures):
    top_root = os.path.join(root, "top")
    scenarios = sorted(os.listdir(top_root))
    print("\n== Top Builder generated scenarios: %d ==" % len(scenarios))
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
        return
    names = sorted(n for n in os.listdir(tb_root) if n.endswith(".v"))
    tops = [n for n in names if n.startswith("tb_")]
    print("\n== TB Generator testbenches: %d ==" % len(tops))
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


def lint_bypass(root, failures):
    bp_dir = os.path.join(root, "bypass")
    if not os.path.isdir(bp_dir):
        return
    names = sorted(n for n in os.listdir(bp_dir) if n.endswith(".v"))
    print("\n== Bypass Module Builder generated files: %d ==" % len(names))
    for name in names:
        path = os.path.join(bp_dir, name)
        module = name[:-2]
        print("\n-- %s" % path)
        check("bypass/%s iverilog" % name,
              ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module, path],
              failures)
        check("bypass/%s verilator" % name,
              ["verilator", "--lint-only", "-Wall"] + BYPASS_VERILATOR_WAIVERS +
              ["--top-module", module, path], failures)


def first_module(path):
    m = re.search(r"(?m)^module\s+([A-Za-z_]\w*)", open(path,
                  encoding="utf-8").read())
    return m.group(1) if m else None


def lint_mem(root, failures):
    mem_dir = os.path.join(root, "mem")
    if not os.path.isdir(mem_dir):
        return
    names = sorted(n for n in os.listdir(mem_dir) if n.endswith(".v"))
    print("\n== Memory Wrapper Generator: %d (else branch) + fpga ==" %
          len(names))
    for name in names:
        path = os.path.join(mem_dir, name)
        module = name[:-2]
        print("\n-- %s" % path)
        check("mem/%s iverilog" % name,
              ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module, path],
              failures)
        check("mem/%s verilator" % name,
              ["verilator", "--lint-only", "-Wall", "--top-module", module,
               path], failures)
    fpga_dir = os.path.join(root, "mem_fpga")
    if not os.path.isdir(fpga_dir):
        return
    for name in sorted(n for n in os.listdir(fpga_dir)
                       if n.endswith(".v")):
        path = os.path.join(fpga_dir, name)
        module = first_module(path)
        if module is None:
            failures.append("mem_fpga/%s: no module found" % name)
            continue
        print("\n-- %s (FPGA_MEM + stub, top=%s)" % (path, module))
        check("mem_fpga/%s iverilog" % name,
              ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module, path],
              failures)
        check("mem_fpga/%s verilator" % name,
              ["verilator", "--lint-only", "-Wall"] +
              MEM_FPGA_VERILATOR_WAIVERS + ["--top-module", module, path],
              failures)


def main():
    if len(sys.argv) != 2:
        print("usage: run_verilog_lint.py <dump-dir>")
        return 2
    root = os.path.abspath(sys.argv[1])
    print("iverilog: " + tool_version(["iverilog", "-V"]))
    print("verilator: " + tool_version(["verilator", "--version"]))
    print("APB Verilator waivers: " + " ".join(APB_VERILATOR_WAIVERS))
    print("Top Verilator waivers: " + " ".join(TOP_VERILATOR_WAIVERS))
    print("Bypass Verilator waivers: " + " ".join(BYPASS_VERILATOR_WAIVERS))
    print("Mem FPGA Verilator waivers: " +
          " ".join(MEM_FPGA_VERILATOR_WAIVERS))
    failures = []
    lint_apb(root, failures)
    lint_top(root, failures)
    lint_tb(root, failures)
    lint_bypass(root, failures)
    lint_mem(root, failures)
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
