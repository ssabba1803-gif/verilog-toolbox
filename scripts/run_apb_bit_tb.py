#!/usr/bin/env python3
"""Bit-level APB4 write/read simulation for APB Reg Generator RTL.

For every module dumped by the CI LintDump.* tests (lint-dump/apb/*.v)
this runner builds an expected-value vector program from the register
map definition, compiles the RTL with the generic Verilog testbench
tools/apb_reg_generator/tb/apb_bit_tb.v under Icarus Verilog, runs it
with vvp and scores every APB transaction (walking-1, walking-0, PSTRB,
RO/unmapped protection, input byte lanes, output ports, PREADY/PSLVERR).

Usage: run_apb_bit_tb.py <apb-dump-dir> [--report PATH]
Report is written to apb-bit-tb-report.md (or PATH) and, when
GITHUB_STEP_SUMMARY is set, appended to that file for the CI Step Summary.
"""
import argparse
import datetime
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TB_PATH = os.path.join(ROOT, "tools", "apb_reg_generator", "tb",
                       "apb_bit_tb.v")
PSTRB_PATTERNS = [0b0000, 0b0001, 0b0010, 0b0100, 0b1000, 0b0011,
                  0b1100, 0b0101, 0b1010, 0b1111]
KIND_ORDER = ["reset", "walk1", "walk0", "pstrb", "ro", "unmapped",
              "input_pat", "input1", "input0", "output", "w1c", "rc",
              "corner"]
KIND_LABEL = {
    "reset": "리셋 초기값",
    "walk1": "쓰기 비트 walking-1",
    "walk0": "쓰기 비트 walking-0",
    "pstrb": "PSTRB 바이트 레인",
    "ro": "RO/미사용 비트 쓰기 보호",
    "unmapped": "미정의 주소",
    "input_pat": "입력 패턴 읽기",
    "input1": "입력 비트 walking-1",
    "input0": "입력 비트 walking-0",
    "output": "출력 포트 정합성",
    "w1c": "W1C (1 쓰면 0)",
    "rc": "RC (읽으면 0)",
    "corner": "코너(백투백·PSTRB0·비정렬)",
}


def byte_from_cfg(shift):
    def read_byte(cfg):
        return (cfg >> shift) & 0xFF
    return read_byte


def rev_out(regs):
    # rev[3]=r_000[4], rev[2]=r_000[5], rev[1]=r_000[6], rev[0]=r_000[7]
    value = regs.get(0, 0)
    out = 0
    for pos, reg_bit in enumerate([4, 5, 6, 7]):
        out |= ((value >> reg_bit) & 1) << (3 - pos)
    return out


def shown_out(regs):
    return regs.get(1, 0)


# Register maps written from the LintDump test definitions (test_util.h
# baseDoc and test_lint_dump*.cpp), not copied from generated RTL.
# bytes  : I2C byte address -> (writable bit mask, reset value)
# in_bytes: I2C byte address -> function(cfgA) -> read byte
# cfg_bits: cfgA bits connected to the APB read path
# out_bits: register bits (word bit position) that feed the output port
MODULES = {
    "apb_base_mixed": {
        "defines": ["TB_IN_CFG_SLICE"],
        "bytes": {0: (0xFF, 0x00), 1: (0xFF, 0x00)},
        "in_bytes": {2: byte_from_cfg(8)},
        "cfg_width": 16,
        "cfg_bits": list(range(8, 16)),
        "cfg_patterns": [0x0000, 0xFF00, 0xA500, 0x5A00, 0xDD00, 0xB200],
        "ro_cfg": 0xA500,
        "out_fn": None,
        "out_bits": [],
    },
    "apb_input_bigendian": {
        "defines": ["TB_IN_CFG16"],
        "bytes": {},
        "in_bytes": {0: byte_from_cfg(8), 1: byte_from_cfg(0)},
        "cfg_width": 16,
        "cfg_bits": list(range(0, 16)),
        "cfg_patterns": [0x0000, 0xFFFF, 0xA55A, 0x5AA5, 0xDDCC, 0xB2A1],
        "ro_cfg": 0xDDCC,
        "out_fn": None,
        "out_bits": [],
    },
    "apb_reverse_run": {
        "defines": ["TB_OUT_REV"],
        "bytes": {0: (0xFF, 0x00)},
        "in_bytes": {},
        "out_fn": rev_out,
        "out_bits": [4, 5, 6, 7],
    },
    "apb_internal_only": {
        "defines": ["TB_OUT_SHOWN"],
        "bytes": {0: (0xFF, 0x00), 1: (0xFF, 0x00)},
        "in_bytes": {},
        "out_fn": shown_out,
        "out_bits": list(range(8, 16)),
    },
    "apb_read_only_all": {
        "defines": ["TB_IN_CFG8"],
        "bytes": {},
        "in_bytes": {0: byte_from_cfg(0)},
        "cfg_width": 8,
        "cfg_bits": list(range(0, 8)),
        "cfg_patterns": [0x00, 0xFF, 0xA5, 0x5A, 0x81, 0x7E],
        "ro_cfg": 0xA5,
        "out_fn": None,
        "out_bits": [],
    },
    "apb_addr511": {
        "defines": [],
        "bytes": {508: (0xFF, 0x00), 511: (0xFF, 0xAB)},
        "in_bytes": {},
        "out_fn": None,
        "out_bits": [],
    },
    "apb_w1c_reset": {
        "defines": [],
        "bytes": {0: (0, 0x0F), 1: (0xFF, 0x5A)},
        "w1c": {0: 0xFF},
        "in_bytes": {},
        "out_fn": None,
        "out_bits": [],
    },
    "apb_rc_reset": {
        "defines": [],
        "bytes": {0: (0, 0xA5)},
        "rc": {0: 0xFF},
        "in_bytes": {},
        "out_fn": None,
        "out_bits": [],
    },
}


def bits_of(mask):
    return [b for b in range(32) if (mask >> b) & 1]


def bit_ranges(bits):
    if not bits:
        return "-"
    spans = []
    start = prev = bits[0]
    for b in bits[1:]:
        if b == prev + 1:
            prev = b
            continue
        spans.append("%d" % start if start == prev
                     else "%d-%d" % (start, prev))
        start = prev = b
    spans.append("%d" % start if start == prev else "%d-%d" % (start, prev))
    return ", ".join(spans)


class Plan:
    """Builds vector rows and tracks the expected register state."""

    def __init__(self, name, spec):
        self.name = name
        self.spec = spec
        addrs = list(spec["bytes"]) + list(spec["in_bytes"])
        words = {a & ~3 for a in addrs}
        if len(words) != 1:
            raise ValueError("%s: expected one mapped word, got %s"
                             % (name, sorted(words)))
        self.word = words.pop()
        self.regs = {}
        self.cfg = 0
        self.rows = []
        self.walk1_bits = []
        self.walk0_bits = []
        self.in1_bits = []
        self.in0_bits = []
        self.model_reset()

    def model_reset(self):
        self.regs = {a: init for a, (_mask, init) in self.spec["bytes"].items()}

    def addr_w1c(self, addr):
        return self.spec.get("w1c", {}).get(addr, 0)

    def addr_rc(self, addr):
        return self.spec.get("rc", {}).get(addr, 0)

    def read_mask(self, addr):
        if self.addr_w1c(addr) or self.addr_rc(addr):
            return 0xFF
        return self.spec["bytes"][addr][0]

    def model_write(self, word, data, strb):
        # RTL은 워드 정렬 PADDR(case 9'h000 등)만 디코딩한다.
        if word % 4 != 0:
            return
        for lane in range(4):
            if not (strb >> lane) & 1:
                continue
            addr = word + lane
            if addr not in self.spec["bytes"]:
                continue
            rw = self.spec["bytes"][addr][0]
            w1c = self.addr_w1c(addr)
            byte = (data >> (8 * lane)) & 0xFF
            kept = (self.regs[addr] & (~rw & 0xFF)) | (byte & rw)
            self.regs[addr] = kept & (0xFF ^ (byte & w1c))

    def model_read(self, word):
        if word != self.word:
            return 0
        value = 0
        for lane in range(4):
            addr = word + lane
            byte = 0
            if addr in self.spec["bytes"]:
                byte = self.regs[addr] & self.read_mask(addr)
            elif addr in self.spec["in_bytes"]:
                byte = self.spec["in_bytes"][addr](self.cfg) & 0xFF
            value |= byte << (8 * lane)
        for lane in range(4):
            addr = word + lane
            rc = self.addr_rc(addr)
            if addr in self.regs and rc:
                self.regs[addr] &= (~rc & 0xFF)
        return value

    def model_port(self):
        fn = self.spec.get("out_fn")
        return fn(self.regs) if fn else 0

    def writable_mask(self, word):
        mask = 0
        for lane in range(4):
            addr = word + lane
            if addr in self.spec["bytes"]:
                mask |= self.spec["bytes"][addr][0] << (8 * lane)
        return mask

    def add_row(self, op, addr=0, data=0, strb=0, exp_rd=0, exp_pt=0,
                kind=None, name=""):
        self.rows.append({
            "idx": len(self.rows), "op": op, "addr": addr, "data": data,
            "strb": strb, "exp_rd": exp_rd, "exp_pt": exp_pt,
            "kind": kind, "name": name,
        })

    def set_cfg(self, cfg):
        if cfg != self.cfg:
            self.cfg = cfg
            self.add_row("I", data=cfg)

    def reset(self, cfg=0):
        self.cfg = cfg
        self.model_reset()
        self.add_row("S", data=cfg)

    def write(self, word, data, strb, kind, name):
        self.model_write(word, data, strb)
        self.add_row("W", addr=word, data=data, strb=strb,
                     kind=kind, name=name)

    def read(self, word, kind, name):
        self.add_row("R", addr=word, exp_rd=self.model_read(word),
                     exp_pt=self.model_port(), kind=kind, name=name)

    def burst(self, word, data, strb, kind, name):
        """Back-to-back write then read with PSEL held high (TB op B)."""
        self.model_write(word, data, strb)
        self.add_row("B", addr=word, data=data, strb=strb,
                     exp_rd=self.model_read(word), exp_pt=self.model_port(),
                     kind=kind, name=name)


def build_plan(name, spec):
    p = Plan(name, spec)
    word = p.word
    wmask = p.writable_mask(word)
    wbits = bits_of(wmask)

    # 1) Reset state right after PRESETn release.
    p.reset(cfg=0)
    p.read(word, "reset", "PRESETn 해제 직후 초기값")

    # 1b) W1C(1 쓰면 0) / RC(읽으면 0) / Reset 값 검증.
    if spec.get("w1c"):
        p.reset(cfg=0)
        p.read(word, "w1c", "W1C: 리셋 값 확인")
        p.write(word, 0x00000000, 0xF, "w1c", "W1C: 0 쓰기는 값 유지")
        p.read(word, "w1c", "W1C: 0 쓰기 후 값 유지")
        p.write(word, 0xFFFFFFFF, 0xF, "w1c", "W1C: 1 쓰면 해당 비트 0")
        p.read(word, "w1c", "W1C: 1 쓰기 후 0 확인")
        p.reset(cfg=0)
        p.read(word, "w1c", "W1C: 리셋 후 초기값 복귀")
    if spec.get("rc"):
        p.reset(cfg=0)
        p.read(word, "rc", "RC: 리셋 값 읽기")
        p.read(word, "rc", "RC: 두 번째 읽기는 0")
        p.write(word, 0xFFFFFFFF, 0xF, "rc", "RC: 쓰기 무시")
        p.read(word, "rc", "RC: 쓰기 후에도 0")
        p.reset(cfg=0)
        p.read(word, "rc", "RC: 리셋 후 초기값 복귀")
        p.read(word, "rc", "RC: 다시 읽으면 0")

    # 2) Walking-1 / walking-0 on every writable bit.
    if wbits:
        for bit in wbits:
            data = 1 << bit
            p.write(word, data, 0xF, "walk1",
                    "walking-1 bit %d: 0x%08X write" % (bit, data))
            p.read(word, "walk1", "walking-1 bit %d: readback/port" % bit)
        p.walk1_bits = list(wbits)
        p.write(word, 0xFFFFFFFF, 0xF, "walk0",
                "walking-0 seed: 0xFFFFFFFF write")
        for bit in wbits:
            data = 0xFFFFFFFF ^ (1 << bit)
            p.write(word, data, 0xF, "walk0",
                    "walking-0 bit %d: 0x%08X write" % (bit, data))
            p.read(word, "walk0", "walking-0 bit %d: readback/port" % bit)
        p.walk0_bits = list(wbits)

        # 3) PSTRB byte lane masking, set and clear directions.
        p.reset(cfg=0)
        p.write(word, 0x00000000, 0xF, "pstrb",
                "PSTRB seed: 0x00000000 write (1111)")
        for strb in PSTRB_PATTERNS:
            p.write(word, 0xFFFFFFFF, strb, "pstrb",
                    "PSTRB=%s: 0xFFFFFFFF write" % format(strb, "04b"))
            p.read(word, "pstrb", "PSTRB=%s: readback after set" % format(strb, "04b"))
        p.write(word, 0xFFFFFFFF, 0xF, "pstrb",
                "PSTRB seed: 0xFFFFFFFF write (1111)")
        for strb in PSTRB_PATTERNS:
            p.write(word, 0x00000000, strb, "pstrb",
                    "PSTRB=%s: 0x00000000 write" % format(strb, "04b"))
            p.read(word, "pstrb", "PSTRB=%s: readback after clear" % format(strb, "04b"))

    # 4) Read-only / input bits and unmapped lanes resist writes.
    if spec["in_bytes"]:
        p.set_cfg(spec["ro_cfg"])
        p.read(word, "ro", "입력 기준값 cfgA=0x%04X" % spec["ro_cfg"])
    if wbits:
        for data in (0xFFFFFFFF, 0x00000000):
            p.write(word, data, 0xF, "ro",
                    "RO/미사용 레인 보호: 0x%08X write" % data)
            p.read(word, "ro", "RO/미사용 레인 보호: readback")
    else:
        for strb in PSTRB_PATTERNS:
            p.write(word, 0xFFFFFFFF, strb, "ro",
                    "읽기 전용 write 무시: PSTRB=%s" % format(strb, "04b"))
            p.read(word, "ro", "읽기 전용 readback: PSTRB=%s" % format(strb, "04b"))
    for bit in (b for b in range(32) if b not in wbits):
        p.write(word, 1 << bit, 0xF, "ro",
                "RO/미사용 bit %d: walking-1 write" % bit)
        p.read(word, "ro", "RO/미사용 bit %d: readback 불변" % bit)

    # 5) Unmapped addresses read 0 and writes are ignored.
    candidates = [0x000, 0x004, 0x008, 0x0FC, 0x1F8, 0x1FC]
    unmapped = [a for a in candidates if a != word]
    picks = sorted({unmapped[0], unmapped[len(unmapped) // 2], unmapped[-1]})
    for addr in picks:
        p.read(addr, "unmapped", "미정의 주소 0x%03X read = 0" % addr)
        p.write(addr, 0xFFFFFFFF, 0xF, "unmapped",
                "미정의 주소 0x%03X write 무시" % addr)
        p.read(word, "unmapped",
               "미정의 주소 write 후 word 0x%03X 불변" % word)
        p.read(addr, "unmapped", "미정의 주소 0x%03X read 여전히 0" % addr)

    # 6) Input port reads, walking-1/0 over each connected cfgA bit.
    if spec["in_bytes"]:
        p.set_cfg(0)
        p.read(word, "input_pat", "cfgA=0x0000 읽기")
        for value in spec["cfg_patterns"]:
            p.set_cfg(value)
            p.read(word, "input_pat", "cfgA=0x%04X → PRDATA 조립" % value)
        for bit in spec["cfg_bits"]:
            p.set_cfg(1 << bit)
            p.read(word, "input1", "cfgA walking-1 bit %d" % bit)
        p.in1_bits = list(spec["cfg_bits"])
        all_ones = (1 << spec["cfg_width"]) - 1
        for bit in spec["cfg_bits"]:
            p.set_cfg(all_ones ^ (1 << bit))
            p.read(word, "input0", "cfgA walking-0 bit %d" % bit)
        p.in0_bits = list(spec["cfg_bits"])

    # 7) Output port pin consistency.
    obits = spec.get("out_bits") or []
    if obits:
        for data in (0x00000000, 0xFFFFFFFF):
            p.write(word, data, 0xF, "output",
                    "output 포트: 0x%08X write" % data)
            p.read(word, "output", "output 포트: readback/pin 확인")
        for bit in obits:
            p.write(word, 1 << bit, 0xF, "output",
                    "output walking-1 reg bit %d" % bit)
            p.read(word, "output", "output walking-1 reg bit %d: pin" % bit)

    # 8) Corner cases: PSTRB=0000 write ignored, unaligned PADDR, and
    #    back-to-back write->read with PSEL held high (no idle cycle).
    p.reset(cfg=0)
    if wbits:
        p.write(word, 0xA5A5A5A5, 0xF, "corner",
                "corner seed: 0xA5A5A5A5 write")
        p.write(word, 0x5A5A5A5A, 0x0, "corner",
                "PSTRB=0000 write 무시")
        p.read(word, "corner", "PSTRB=0000 뒤 값 유지")
        p.burst(word, 0x3C3C3C3C, 0xF, "corner",
                "연속 백투백 write→read")
        p.burst(word, 0xFFFF0000, 0xF, "corner",
                "연속 백투백 write→read 2회째")
    unaligned = word + 1
    p.read(unaligned, "corner",
           "비정렬 PADDR 0x%03X read = 0" % unaligned)
    p.write(unaligned, 0xFFFFFFFF, 0xF, "corner",
            "비정렬 PADDR 0x%03X write 무시" % unaligned)
    p.read(word, "corner", "비정렬 write 뒤 word 불변")

    # 9) PRESETn returns every register to its reset value.
    p.write(word, 0xFFFFFFFF, 0xF, "reset", "리셋 복귀 전 0xFFFFFFFF write")
    p.read(word, "reset", "리셋 복귀 전 readback")
    p.reset(cfg=0)
    p.read(word, "reset", "PRESETn 재인가 후 초기값 복귀")
    return p


def write_vectors(plan, path):
    with open(path, "w", encoding="utf-8") as handle:
        for row in plan.rows:
            handle.write("%d %s %03x %08x %x %08x %04x\n" % (
                row["idx"], row["op"], row["addr"], row["data"],
                row["strb"], row["exp_rd"], row["exp_pt"]))


CHECK_RE = re.compile(
    r"^CHECK (\d+) (PASS|FAIL) op=(\S+) addr=([0-9a-fx]+) "
    r"exp_rdata=([0-9a-fx]+) got_rdata=([0-9a-fx]+) "
    r"exp_port=([0-9a-fx]+) got_port=([0-9a-fx]+) "
    r"pready=(\S+) pslverr=(\S+)$")


def find_tool(env_name, default):
    value = os.environ.get(env_name)
    if value:
        return value
    found = shutil.which(default)
    return found or default


def run_module(name, dut_path, plan, args):
    result = {
        "module": name, "checks": 0, "pass": 0, "fail": 0,
        "walk1": plan.walk1_bits, "walk0": plan.walk0_bits,
        "in1": plan.in1_bits, "in0": plan.in0_bits,
        "kinds": {}, "failures": [], "error": None, "log": "",
    }
    work = tempfile.mkdtemp(prefix="apb-bit-tb-%s-" % name)
    try:
        vec_path = os.path.join(work, "vectors.txt")
        out_path = os.path.join(work, "sim.vvp")
        write_vectors(plan, vec_path)
        cmd = [args.iverilog, "-g2001", "-s", "apb_bit_tb", "-o", out_path,
               "-DTB_DUT=" + name]
        cmd += ["-D" + d for d in MODULES[name]["defines"]]
        cmd += [TB_PATH, dut_path]
        comp = subprocess.run(cmd, capture_output=True, text=True,
                              timeout=120)
        if comp.returncode != 0:
            result["error"] = ("iverilog compile failed (exit %d): %s"
                               % (comp.returncode,
                                  (comp.stderr or comp.stdout).strip()))
            return result
        sim = subprocess.run([args.vvp, out_path, "+VECTORS=" + vec_path],
                             capture_output=True, text=True, timeout=180)
        log = sim.stdout + sim.stderr
        result["log"] = log
        if sim.returncode != 0:
            result["error"] = ("vvp exited %d: %s"
                               % (sim.returncode, log.strip()[-400:]))
            return result
        if "TB_DONE" not in log:
            result["error"] = ("simulation did not finish (TB_DONE missing)")
            return result
        rows = {r["idx"]: r for r in plan.rows
                if r["op"] in ("W", "R", "B")}
        seen = set()
        for line in log.splitlines():
            match = CHECK_RE.match(line.strip())
            if not match:
                continue
            idx = int(match.group(1))
            verdict = match.group(2)
            row = rows.get(idx)
            if row is None:
                result["error"] = "CHECK for unknown vector idx %d" % idx
                continue
            seen.add(idx)
            kind = row["kind"]
            stats = result["kinds"].setdefault(kind, {"checks": 0,
                                                      "pass": 0, "fail": 0})
            stats["checks"] += 1
            result["checks"] += 1
            if verdict == "PASS":
                stats["pass"] += 1
                result["pass"] += 1
                continue
            stats["fail"] += 1
            result["fail"] += 1
            result["failures"].append({
                "idx": idx, "kind": kind, "name": row["name"],
                "op": row["op"], "addr": row["addr"],
                "vec_data": row["data"], "vec_strb": row["strb"],
                "exp_rd": match.group(5), "got_rd": match.group(6),
                "exp_pt": match.group(7), "got_pt": match.group(8),
                "pready": match.group(9), "pslverr": match.group(10),
            })
        missing = sorted(set(rows) - seen)
        if missing:
            result["error"] = ("%d vector(s) produced no CHECK line: %s"
                               % (len(missing), missing[:10]))
        return result
    except subprocess.TimeoutExpired as exc:
        result["error"] = "timeout: %s" % exc
        return result
    finally:
        if not args.keep_work:
            shutil.rmtree(work, ignore_errors=True)


def tool_version(tool, flag):
    try:
        res = subprocess.run([tool, flag], capture_output=True, text=True,
                             timeout=30)
        lines = (res.stdout + res.stderr).strip().splitlines()
        return lines[0] if lines else "(no version output)"
    except (OSError, subprocess.SubprocessError) as exc:
        return "(unavailable: %s)" % exc


def render_report(results, apb_dir, errors, args, iverilog_ver, vvp_ver):
    total_checks = sum(r["checks"] for r in results)
    total_pass = sum(r["pass"] for r in results)
    total_fail = sum(r["fail"] for r in results)
    all_ok = not errors and all(r["error"] is None and r["fail"] == 0
                                for r in results)
    now = datetime.datetime.now(datetime.timezone.utc).strftime(
        "%Y-%m-%d %H:%M:%S UTC")
    lines = []
    lines.append("# APB Reg Generator 비트 단위 Write/Read 시뮬레이션 리포트")
    lines.append("")
    lines.append("- 실행 시각: %s" % now)
    lines.append("- 대상 RTL: `%s` (LintDump.* 가 생성한 APB RTL %d개)"
                 % (apb_dir, len(results)))
    lines.append("- 테스트벤치: `tools/apb_reg_generator/tb/apb_bit_tb.v`")
    lines.append("- 실행기: `scripts/run_apb_bit_tb.py`")
    lines.append("- 시뮬레이터: %s / %s" % (iverilog_ver, vvp_ver))
    lines.append("- 결과: **%s** — 총 %d 체크, PASS %d, FAIL %d"
                 % ("ALL PASS" if all_ok else "FAIL", total_checks,
                    total_pass, total_fail))
    lines.append("")
    if errors:
        lines.append("## 실행 오류")
        lines.append("")
        for err in errors:
            lines.append("- %s" % err)
        lines.append("")
    lines.append("## 모듈별 요약")
    lines.append("")
    lines.append("| 모듈 | 총 체크 | PASS | FAIL | 쓰기 walking-1 | "
                 "쓰기 walking-0 | 입력 walking-1 | 입력 walking-0 | 결과 |")
    lines.append("|---|---:|---:|---:|---:|---:|---:|---:|---|")
    for r in results:
        status = "PASS" if (r["error"] is None and r["fail"] == 0) else "FAIL"
        lines.append("| `%s` | %d | %d | %d | %d | %d | %d | %d | %s |" % (
            r["module"], r["checks"], r["pass"], r["fail"],
            len(r["walk1"]), len(r["walk0"]), len(r["in1"]), len(r["in0"]),
            status))
    lines.append("| **합계** | **%d** | **%d** | **%d** | **%d** | **%d** | "
                 "**%d** | **%d** | **%s** |" % (
                     total_checks, total_pass, total_fail,
                     sum(len(r["walk1"]) for r in results),
                     sum(len(r["walk0"]) for r in results),
                     sum(len(r["in1"]) for r in results),
                     sum(len(r["in0"]) for r in results),
                     "PASS" if all_ok else "FAIL"))
    lines.append("")
    lines.append("## 비트 단위 검증 범위 (walking-1 / walking-0)")
    lines.append("")
    lines.append("| 모듈 | 쓰기 가능 비트 (PWDATA 기준) | 입력 cfgA 비트 | "
                 "출력 포트 비트 |")
    lines.append("|---|---|---|---|")
    for r in results:
        spec = MODULES[r["module"]]
        out_bits = ", ".join(str(b) for b in (spec.get("out_bits") or []))
        lines.append("| `%s` | %s | %s | %s |" % (
            r["module"], bit_ranges(r["walk1"]), bit_ranges(r["in1"]),
            out_bits or "-"))
    lines.append("")
    lines.append("쓰기 가능 비트는 모든 비트를 하나씩 walking-1(그 비트만 1)과 "
                 "walking-0(그 비트만 0)으로 write/read했고, RO/미사용 비트 위치는 "
                 "32비트 전체를 하나씩 walking-1로 write해 읽기값이 변하지 않는지 "
                 "확인했습니다. PSTRB 10조합(0000/0001/0010/0100/1000/0011/"
                 "1100/0101/1010/1111)으로 set·clear 방향 바이트 레인 마스킹을 "
                 "검증했습니다.")
    lines.append("코너 케이스로 PSTRB=0000 쓰기 무시, 비정렬 PADDR(워드+1) 읽기 0·"
                 "쓰기 무시, PSEL을 유지한 연속 백투백 write→read를 추가로 "
                 "검증했습니다.")
    lines.append("모든 APB 트랜잭션은 SETUP(PSEL=1, PENABLE=0) → "
                 "ENABLE(PSEL=1, PENABLE=1) 2사이클로 구동했고, "
                 "각 체크에서 `PREADY == 1'b1` 과 `PSLVERR == 1'b0` 을 "
                 "함께 확인했습니다.")
    lines.append("쓰기 체크(W)는 PREADY/PSLVERR, 읽기 체크(R)는 PRDATA·"
                 "출력 포트 핀·PREADY·PSLVERR를 한 번에 비교합니다.")
    lines.append("")
    lines.append("## 카테고리별 체크 수")
    lines.append("")
    header = "| 모듈 | " + " | ".join(KIND_LABEL[k] for k in KIND_ORDER) + " |"
    lines.append(header)
    lines.append("|---|" + "---:|" * len(KIND_ORDER))
    for r in results:
        cells = []
        for kind in KIND_ORDER:
            st = r["kinds"].get(kind)
            if not st:
                cells.append("-")
            elif st["fail"]:
                cells.append("%d (FAIL %d)" % (st["checks"], st["fail"]))
            else:
                cells.append(str(st["checks"]))
        lines.append("| `%s` | %s |" % (r["module"], " | ".join(cells)))
    lines.append("")
    lines.append("## 실패 상세")
    lines.append("")
    fail_rows = []
    for r in results:
        for f in r["failures"]:
            fail_rows.append((r["module"], f))
    if not fail_rows:
        lines.append("실패 0건 — 기대값과 실측값 불일치가 없습니다.")
    else:
        lines.append("| 모듈 | # | 카테고리 | 항목 | op | addr | "
                     "기대 PRDATA | 실측 PRDATA | 기대 포트 | 실측 포트 | "
                     "PREADY | PSLVERR |")
        lines.append("|---|---:|---|---|---|---|---|---|---|---|---|---|")
        for module, f in fail_rows[:200]:
            lines.append("| `%s` | %d | %s | %s | %s | 0x%03X | 0x%s | "
                         "0x%s | 0x%s | 0x%s | %s | %s |" % (
                             module, f["idx"], f["kind"], f["name"],
                             f["op"], f["addr"], f["exp_rd"], f["got_rd"],
                             f["exp_pt"], f["got_pt"], f["pready"],
                             f["pslverr"]))
        if len(fail_rows) > 200:
            lines.append("")
            lines.append("(실패 %d건 중 상위 200건만 표시)"
                         % len(fail_rows))
    lines.append("")
    lines.append("## 실행 방법")
    lines.append("")
    lines.append("```")
    lines.append("python3 scripts/run_apb_bit_tb.py lint-dump/apb")
    lines.append("```")
    lines.append("")
    lines.append("CI `verilog-lint` 워크플로의 APB 비트 단위 테스트 단계가 "
                 "이 리포트를 `$GITHUB_STEP_SUMMARY`에 남기고 "
                 "`apb-bit-tb-report` 아티팩트로 업로드합니다.")
    lines.append("")
    return "\n".join(lines), all_ok, (total_checks, total_pass, total_fail)


def print_console(results, errors, all_ok, totals):
    print("== APB bit-level write/read testbench (iverilog + vvp) ==")
    print("%-24s %7s %6s %6s %7s %7s %6s %6s" % (
        "module", "checks", "PASS", "FAIL", "W1bits", "W0bits", "InW1",
        "InW0"))
    for r in results:
        print("%-24s %7d %6d %6d %7d %7d %6d %6d  %s" % (
            r["module"], r["checks"], r["pass"], r["fail"],
            len(r["walk1"]), len(r["walk0"]), len(r["in1"]), len(r["in0"]),
            "ERROR" if r["error"] else ("PASS" if r["fail"] == 0
                                        else "FAIL")))
    print("%-24s %7d %6d %6d" % ("TOTAL", totals[0], totals[1], totals[2]))
    for r in results:
        if r["error"]:
            print("[ERROR] %s: %s" % (r["module"], r["error"]))
        for f in r["failures"][:20]:
            print("[FAIL] %s #%d %s | %s | op=%s addr=%03X "
                  "exp_rd=%s got_rd=%s exp_pt=%s got_pt=%s pready=%s "
                  "pslverr=%s" % (
                      r["module"], f["idx"], f["kind"], f["name"], f["op"],
                      f["addr"], f["exp_rd"], f["got_rd"], f["exp_pt"],
                      f["got_pt"], f["pready"], f["pslverr"]))
    for err in errors:
        print("[ERROR] " + err)
    print("RESULT: " + ("ALL PASS" if all_ok else "FAIL"))


def main():
    parser = argparse.ArgumentParser(
        description="Bit-level APB4 write/read testbench for APB Reg "
                    "Generator RTL")
    parser.add_argument("apb_dir",
                        help="directory holding dumped APB .v files")
    parser.add_argument("--report", default="apb-bit-tb-report.md",
                        help="markdown report output path")
    parser.add_argument("--keep-work", action="store_true",
                        help="keep temporary build/vector directories")
    args = parser.parse_args()
    args.iverilog = find_tool("IVERILOG", "iverilog")
    args.vvp = find_tool("VVP", "vvp")
    apb_dir = os.path.abspath(args.apb_dir)
    errors = []
    results = []
    if not os.path.isdir(apb_dir):
        errors.append("APB dump directory not found: %s" % apb_dir)
    else:
        found = sorted(f[:-2] for f in os.listdir(apb_dir)
                       if f.endswith(".v"))
        for name in found:
            if name not in MODULES:
                errors.append("no bit-level schema for dumped module: %s"
                              % name)
        for name in sorted(MODULES):
            if name not in found:
                errors.append("missing dumped RTL for module: %s.v" % name)
        for name in found:
            if name not in MODULES:
                continue
            spec = MODULES[name]
            try:
                plan = build_plan(name, spec)
            except ValueError as exc:
                errors.append(str(exc))
                continue
            dut = os.path.join(apb_dir, name + ".v")
            results.append(run_module(name, dut, plan, args))
    iverilog_ver = tool_version(args.iverilog, "-V")
    vvp_ver = tool_version(args.vvp, "-V")
    report, all_ok, totals = render_report(results, args.apb_dir, errors,
                                           args, iverilog_ver, vvp_ver)
    with open(args.report, "w", encoding="utf-8") as handle:
        handle.write(report)
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary:
        with open(summary, "a", encoding="utf-8") as handle:
            handle.write(report)
    print_console(results, errors, all_ok, totals)
    print("report: " + os.path.abspath(args.report))
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
