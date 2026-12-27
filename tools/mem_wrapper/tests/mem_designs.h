#pragma once
#include <QString>
#include "mem_test_util.h"

namespace memtest {

inline mem::Design sram1p(const QString& module = "sram_1p_example") {
  mem::Design d = base("SRAM_1P", module, 1024, 8, "READ_FIRST");
  port(d, "input", 1, "clk", "clka");
  port(d, "input", 1, "en", "ena");
  port(d, "input", 1, "we", "wea");
  port(d, "input", 10, "addr", "addra");
  port(d, "input", 8, "din", "dina");
  port(d, "output", 8, "dout", "douta");
  return d;
}

inline mem::Design sram2p(const QString& module = "sram_2p_example") {
  mem::Design d = base("SRAM_2P", module, 1024, 8, "READ_FIRST");
  port(d, "input", 1, "clka", "clka");
  port(d, "input", 1, "ena", "ena");
  port(d, "input", 1, "wea", "wea");
  port(d, "input", 10, "addra", "addra");
  port(d, "input", 8, "dina", "dina");
  port(d, "input", 1, "clkb", "clkb");
  port(d, "input", 1, "enb", "enb");
  port(d, "input", 10, "addrb", "addrb");
  port(d, "output", 8, "doutb", "doutb");
  return d;
}

inline mem::Design rom(const QString& initAbs,
                       const QString& module = "rom_example") {
  mem::Design d = base("ROM", module, 16, 8, "READ_FIRST");
  set(d, "init file", initAbs);
  port(d, "input", 1, "clk", "clka");
  port(d, "input", 1, "en", "ena");
  port(d, "input", 4, "addr", "addra");
  port(d, "output", 8, "dout", "douta");
  return d;
}

inline mem::Design controller(const QString& type) {
  const bool sdram = type == "SDRAM";
  const QString module = sdram ? "sdram_wrapper" : "dram_wrapper";
  const int depth = sdram ? 4096 : 65536;
  const int width = sdram ? 16 : 32;
  const int aw = sdram ? 12 : 16;
  mem::Design d = base(type, module, depth, width, "WRITE_FIRST");
  set(d, "ip module name", "mig_7series_0");
  port(d, "input", 1, "clk", "clk");
  port(d, "input", 1, "rst", "rst");
  port(d, "input", 1, "we", "we");
  port(d, "input", aw, "addr", "addr");
  port(d, "input", width, "wdata", "wdata");
  port(d, "output", width, "rdata", "rdata");
  port(d, "output", 1, "valid", "valid");
  return d;
}

}  // namespace memtest
