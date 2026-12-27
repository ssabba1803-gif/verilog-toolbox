#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::set;

TEST(MemGen, RomModelAndControllerBranch) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString hexPath = dir.filePath("rom_init.hex");
  QFile f(hexPath);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write(QString("00\n01\n").toUtf8());
  f.close();
  mem::Design d = memtest::rom(hexPath, "tiny_rom");
  set(d, "depth", "2");
  set(d, "addr width", "auto");
  d.rawPorts[2].bitDepth = "1";
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  EXPECT_TRUE(r.verilog.contains("initial begin"));
  EXPECT_TRUE(r.verilog.contains("$readmemh(\"tiny_rom.hex\", mem);"));
  EXPECT_TRUE(r.verilog.contains("always @(posedge clk) begin"));
  EXPECT_FALSE(r.verilog.contains("wea"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Load_Init_File {true}"));
}

TEST(MemGen, CustomIpNameAndControllerFpgaBranch) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::controller("DRAM"), r));
  EXPECT_TRUE(r.verilog.contains("mig_7series_0 u_ip ("));
  EXPECT_TRUE(r.verilog.contains(".addr (addr)"));
  EXPECT_TRUE(r.verilog.contains(".wdata (wdata)"));
  EXPECT_TRUE(r.verilog.contains("input  wire [15:0] addr,"));
  EXPECT_TRUE(r.verilog.contains("output wire [31:0] rdata,"));
  mem::Design d = memtest::sram1p();
  set(d, "ip module name", "my_ram_ip");
  ASSERT_TRUE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(r.verilog.contains("my_ram_ip u_ip"));
  EXPECT_TRUE(r.tcl.contains("-module_name my_ram_ip"));
  EXPECT_TRUE(r.tcl.contains("[get_ips my_ram_ip]"));
}
