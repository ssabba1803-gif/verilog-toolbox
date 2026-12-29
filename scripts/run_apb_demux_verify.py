#!/usr/bin/env python3
"""Static + dynamic verification for APB Demux Gen generated RTL.

Each design directory under <root> (dumped by LintDump.ApbDemux* tests)
holds global_define.vh and apb_demux_<SubTop>.v files. For every module:

  static  : macro/port consistency + `iverilog -g2001 -Wall` +
            `verilator --lint-only -Wall` (0 warnings)
  dynamic : generated Verilog testbench under Icarus Verilog (iverilog + vvp)
            - BASE / mid / END hit -> one-hot PSEL_<ALG>
            - M_PSEL=0 -> all PSEL_* == 0 and default master response
            - selected slave PREADY/PRDATA/PSLVERR pass-through (0 and 1)
            - unmapped (BASE-1, END+1, gap, 0xFFFF) -> no PSEL, PREADY=1,
              PRDATA=32'h0, PSLVERR=1'b0

Usage: run_apb_demux_verify.py <apb-demux-dump-root>
"""
import os
import re
import subprocess
import sys
import tempfile

# The user-confirmed code format compares M_PADDR against `APB_<ALG>_BASE /
# `APB_<ALG>_END. When a range starts at 0x0000 or ends at 0xFFFF those
# comparisons are constant for Verilator (-Wall UNSIGNED / CMPCONST). The
# expression itself is fixed by spec, so only these two boundary warnings are
# waived for APB Demux files; all other warnings remain errors.
DMX_VERILATOR_WAIVERS = ["-Wno-UNSIGNED", "-Wno-CMPCONST"]


def run(cmd, cwd=None):
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True,
                          timeout=180)


def tool_version(cmd):
    res = run(cmd)
    out = (res.stdout + res.stderr).strip().splitlines()
    return out[0] if out else "(no version output)"


def has_warning(text):
    low = text.lower()
    return "warning" in low or "%error" in low


def parse_defines(path):
    text = open(path, encoding="utf-8").read()
    out = {}
    pat = re.compile(r"`define\s+APB_(\w+?)_(BASE|END)\s+16'h([0-9A-Fa-f]{4})")
    for m in pat.finditer(text):
        out.setdefault(m.group(1), {})[m.group(2)] = m.group(3).upper()
    return out


def parse_module(path):
    text = open(path, encoding="utf-8").read()
    pat = re.compile(
        r"assign\s+PSEL_(\w+)\s*=\s*M_PSEL\s*&&\s*\(M_PADDR\s*>=\s*"
        r"`APB_(\w+)_BASE\)\s*&&\s*\(M_PADDR\s*<=\s*`APB_\2_END\);")
    return text, [(m.group(1), m.group(2)) for m in pat.finditer(text)]


def consistency_problems(module, text, assigns, defines):
    probs = []
    if '`include "global_define.vh"' not in text:
        probs.append("%s: global_define.vh include missing" % module)
    if ("module %s (" % module) not in text:
        probs.append("%s: module declaration missing" % module)
    for port in ("M_PSEL", "M_PADDR", "M_PREADY", "M_PRDATA", "M_PSLVERR"):
        if port not in text:
            probs.append("%s: master port %s missing" % (module, port))
    if not assigns:
        probs.append("%s: no PSEL assign found" % module)
    for alg, prefix in assigns:
        d = defines.get(prefix)
        if d is None or "BASE" not in d or "END" not in d:
            probs.append("%s: define APB_%s_* missing" % (module, prefix))
        elif prefix != alg.upper():
            probs.append("%s: define prefix %s != Algorithm %s"
                         % (module, prefix, alg))
        for p in ("PSEL_" + alg, "PREADY_" + alg, "PRDATA_" + alg,
                  "PSLVERR_" + alg):
            if p not in text:
                probs.append("%s: slave port %s missing" % (module, p))
        if ("M_PREADY  = PREADY_%s;" % alg) not in text:
            probs.append("%s: mux PREADY %s missing" % (module, alg))
        if ("M_PRDATA  = PRDATA_%s;" % alg) not in text:
            probs.append("%s: mux PRDATA %s missing" % (module, alg))
        if ("M_PSLVERR = PSLVERR_%s;" % alg) not in text:
            probs.append("%s: mux PSLVERR %s missing" % (module, alg))
    for d in ("M_PREADY  = 1'b1;", "M_PRDATA  = 32'h0;",
              "M_PSLVERR = 1'b0;"):
        if d not in text:
            probs.append("%s: unmapped default missing (%s)" % (module, d))
    return probs


def unmapped_addresses(slaves):
    def mapped(addr):
        return any(b <= addr <= e for _, b, e in slaves)

    cand = []
    for _, b, e in slaves:
        cand += [b - 1, e + 1]
    cand += [0, 0xFFFF]
    out = sorted({a for a in cand
                  if 0 <= a <= 0xFFFF and not mapped(a)})
    return out


def mask_literal(n, i):
    return "%d'b%s" % (n, format(1 << i, "0%db" % n))


def addr_lit(a):
    return "16'h%04X" % a


def build_tb(module, slaves):
    """slaves: list of (alg, base, end)."""
    n = len(slaves)
    lines = ["module tb_%s;" % module, ""]
    lines += ["  reg          M_PSEL;", "  reg  [15:0]  M_PADDR;",
              "  wire         M_PREADY;", "  wire [31:0]  M_PRDATA;",
              "  wire         M_PSLVERR;"]
    for alg, _, _ in slaves:
        lines += ["  wire PSEL_%s;" % alg,
                  "  reg  PREADY_%s;" % alg,
                  "  reg  [31:0] PRDATA_%s;" % alg,
                  "  reg  PSLVERR_%s;" % alg]
    bus = ", ".join("PSEL_" + a for a, _, _ in reversed(slaves))
    lines.append("  wire [%d:0] psel_bus;" % (n - 1))
    if n == 1:
        lines.append("  assign psel_bus = PSEL_%s;" % slaves[0][0])
    else:
        lines.append("  assign psel_bus = {%s};" % bus)
    lines += ["  integer errors;", "  integer checks;", ""]
    conns = [".M_PSEL(M_PSEL)", ".M_PADDR(M_PADDR)", ".M_PREADY(M_PREADY)",
             ".M_PRDATA(M_PRDATA)", ".M_PSLVERR(M_PSLVERR)"]
    for alg, _, _ in slaves:
        conns += [".PSEL_%s(PSEL_%s)" % (alg, alg),
                  ".PREADY_%s(PREADY_%s)" % (alg, alg),
                  ".PRDATA_%s(PRDATA_%s)" % (alg, alg),
                  ".PSLVERR_%s(PSLVERR_%s)" % (alg, alg)]
    lines.append("  %s dut (" % module)
    for i, c in enumerate(conns):
        lines.append("    %s%s" % (c, "," if i + 1 < len(conns) else ""))
    lines += ["  );", ""]

    lines += ["  task set_idle;", "    begin"]
    for i, (alg, _, _) in enumerate(slaves):
        lines.append("      PREADY_%s = 1'b0; PRDATA_%s = 32'hDEAD%04X; "
                     "PSLVERR_%s = 1'b1;" % (alg, alg, i + 1, alg))
    lines += ["    end", "  endtask", ""]

    lines += ["  task check_sel;", "    input [15:0] addr;",
              "    input [%d:0] mask;" % (n - 1), "    begin",
              "      M_PSEL = 1'b1; M_PADDR = addr; #1;",
              "      checks = checks + 1;",
              "      if (psel_bus !== mask) begin",
              "        errors = errors + 1;",
              "        $display(\"FAIL PSEL addr=0x%04h psel=%b exp=%b\", "
              "addr, psel_bus, mask);",
              "      end", "    end", "  endtask", ""]

    lines += ["  task check_resp;", "    input [15:0] addr;",
              "    input [%d:0] mask;" % (n - 1),
              "    input [31:0] exp_rdata;", "    input exp_ready;",
              "    input exp_err;", "    begin",
              "      M_PSEL = 1'b1; M_PADDR = addr; #1;",
              "      checks = checks + 1;",
              "      if (psel_bus !== mask || M_PREADY !== exp_ready ||",
              "          M_PRDATA !== exp_rdata || M_PSLVERR !== exp_err) begin",
              "        errors = errors + 1;",
              "        $display(\"FAIL RESP addr=0x%04h psel=%b ready=%b "
              "rdata=%h err=%b\", addr, psel_bus, M_PREADY, M_PRDATA, "
              "M_PSLVERR);",
              "      end", "    end", "  endtask", ""]

    zero = "{%d{1'b0}}" % n
    for name in ("check_unmapped", "check_nosel"):
        psel_val = "1'b1" if name == "check_unmapped" else "1'b0"
        lines += ["  task %s;" % name, "    input [15:0] addr;",
                  "    begin",
                  "      M_PSEL = %s; M_PADDR = addr; #1;" % psel_val,
                  "      checks = checks + 1;",
                  "      if (psel_bus !== %s || M_PREADY !== 1'b1 ||" % zero,
                  "          M_PRDATA !== 32'h0 || M_PSLVERR !== 1'b0) begin",
                  "        errors = errors + 1;",
                  "        $display(\"FAIL %s addr=0x%%04h psel=%%b\", "
                  "addr, psel_bus);" % name.upper(),
                  "      end", "    end", "  endtask", ""]

    lines += ["  initial begin", "    errors = 0; checks = 0;",
              "    M_PSEL = 1'b0; M_PADDR = 16'h0000;", "    set_idle();",
              "    #1;"]
    for i, (alg, b, e) in enumerate(slaves):
        mid = b + (e - b) // 2
        m = mask_literal(n, i)
        lines.append("    check_sel(%s, %s); // %s BASE" % (addr_lit(b), m, alg))
        lines.append("    check_sel(%s, %s); // %s mid" % (addr_lit(mid), m, alg))
        lines.append("    check_sel(%s, %s); // %s END" % (addr_lit(e), m, alg))
    for i, (alg, b, e) in enumerate(slaves):
        m = mask_literal(n, i)
        low = 0xA5A50001 + i
        high = 0x5A5A0001 + i
        lines.append("    set_idle();")
        lines.append("    PREADY_%s = 1'b0; PRDATA_%s = 32'h%08X; "
                     "PSLVERR_%s = 1'b1;" % (alg, alg, low, alg))
        lines.append("    check_resp(%s, %s, 32'h%08X, 1'b0, 1'b1);"
                     % (addr_lit(b), m, low))
        lines.append("    set_idle();")
        lines.append("    PREADY_%s = 1'b1; PRDATA_%s = 32'h%08X; "
                     "PSLVERR_%s = 1'b0;" % (alg, alg, high, alg))
        lines.append("    check_resp(%s, %s, 32'h%08X, 1'b1, 1'b0);"
                     % (addr_lit(e), m, high))
    lines.append("    set_idle();")
    for a in unmapped_addresses(slaves):
        lines.append("    check_unmapped(%s);" % addr_lit(a))
    lines.append("    set_idle();")
    for alg, b, _ in slaves:
        lines.append("    check_nosel(%s); // %s" % (addr_lit(b), alg))
    lines += ["    if (errors == 0) begin",
              "      $display(\"RESULT: PASS (%0d checks)\", checks);",
              "      $finish;",
              "    end",
              "    $display(\"RESULT: FAIL (%0d errors / %0d checks)\", "
              "errors, checks);",
              "    $fatal(1, \"APB demux testbench failed\");",
              "  end", "endmodule", ""]
    return "\n".join(lines)


def check_static(case, cmd, cwd, failures, stats):
    res = run(cmd, cwd=cwd)
    text = (res.stdout + res.stderr).strip()
    if res.returncode != 0 or has_warning(text):
        failures.append("%s: %s (exit %d)" % (case, text[:400],
                                              res.returncode))
        print("[FAIL] %s: %s" % (case, text[:400]))
        return
    stats["static"] += 1
    print("[PASS] " + case)


def check_dynamic(module, slaves, design_dir, module_file, failures, stats,
                  tmp):
    tb_path = os.path.join(tmp, "tb_%s.v" % module)
    open(tb_path, "w", encoding="utf-8").write(build_tb(module, slaves))
    vvp_path = os.path.join(tmp, "%s.vvp" % module)
    res = run(["iverilog", "-g2012", "-Wall", "-o", vvp_path, tb_path,
               module_file], cwd=design_dir)
    text = (res.stdout + res.stderr).strip()
    if res.returncode != 0 or has_warning(text):
        failures.append("dynamic compile %s: %s" % (module, text[:400]))
        print("[FAIL] dynamic compile %s: %s" % (module, text[:400]))
        return
    res = run(["vvp", vvp_path], cwd=design_dir)
    out = (res.stdout + res.stderr).strip()
    m = re.search(r"RESULT: PASS \((\d+) checks\)", out)
    if res.returncode != 0 or m is None or "RESULT: FAIL" in out:
        failures.append("dynamic sim %s: %s" % (module, out[-600:]))
        print("[FAIL] dynamic sim %s: %s" % (module, out[-600:]))
        return
    stats["dynamic"] += 1
    stats["checks"] += int(m.group(1))
    print("[PASS] dynamic %s (%s checks)" % (module, m.group(1)))


def verify_design(design_dir, failures, stats):
    name = os.path.basename(design_dir.rstrip(os.sep))
    defines = parse_defines(os.path.join(design_dir, "global_define.vh"))
    mods = sorted(f for f in os.listdir(design_dir)
                  if f.startswith("apb_demux_") and f.endswith(".v"))
    print("\n== design '%s': %d module(s) ==" % (name, len(mods)))
    for f in mods:
        module = f[:-2]
        path = os.path.join(design_dir, f)
        text, assigns = parse_module(path)
        probs = consistency_problems(module, text, assigns, defines)
        slaves = []
        for alg, prefix in assigns:
            d = defines.get(prefix, {})
            if "BASE" in d and "END" in d:
                slaves.append((alg, int(d["BASE"], 16), int(d["END"], 16)))
        if probs:
            failures.append("%s consistency: %s" % (module, "; ".join(probs)))
            print("[FAIL] consistency %s: %s" % (module, "; ".join(probs)))
        else:
            stats["consistency"] += 1
            print("[PASS] consistency %s (%d slaves)" % (module, len(slaves)))
        if not slaves:
            failures.append("%s: no slaves parsed" % module)
            continue
        check_static("%s iverilog" % module,
                     ["iverilog", "-g2001", "-Wall", "-tnull", "-s", module,
                      f], design_dir, failures, stats)
        check_static("%s verilator" % module,
                     ["verilator", "--lint-only", "-Wall"]
                     + DMX_VERILATOR_WAIVERS
                     + ["--top-module", module, f],
                     design_dir, failures, stats)
        tmp = tempfile.mkdtemp(prefix="dmx-verify-")
        try:
            check_dynamic(module, slaves, design_dir, path, failures, stats,
                          tmp)
        finally:
            for fn in os.listdir(tmp):
                os.remove(os.path.join(tmp, fn))
            os.rmdir(tmp)


def main():
    if len(sys.argv) != 2:
        print("usage: run_apb_demux_verify.py <apb-demux-dump-root>")
        return 2
    root = os.path.abspath(sys.argv[1])
    print("iverilog: " + tool_version(["iverilog", "-V"]))
    print("verilator: " + tool_version(["verilator", "--version"]))
    print("APB Demux Verilator waivers: " + " ".join(DMX_VERILATOR_WAIVERS))
    if not os.path.isdir(root):
        print("[FAIL] dump root not found: " + root)
        return 1
    designs = sorted(os.path.join(root, d) for d in os.listdir(root)
                     if os.path.isfile(os.path.join(root, d,
                                                    "global_define.vh")))
    if not designs:
        print("[FAIL] no design directory with global_define.vh under " + root)
        return 1
    failures = []
    stats = {"consistency": 0, "static": 0, "dynamic": 0, "checks": 0}
    for d in designs:
        verify_design(d, failures, stats)
    print("\n== SUMMARY ==")
    print("designs=%d consistency=%d static=%d dynamic=%d vvp_checks=%d"
          % (len(designs), stats["consistency"], stats["static"],
             stats["dynamic"], stats["checks"]))
    if failures:
        for f in failures:
            print("[FAIL] " + f)
        print("APB DEMUX VERIFY FAILED: %d problem(s)" % len(failures))
        return 1
    print("ALL APB DEMUX VERIFY PASSED")
    return 0


if __name__ == "__main__":
    sys.exit(main())
