#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::set;

TEST(MemGen, Sram1pHasBothIfdefBranches) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::sram1p(), r))
      << r.errorText().toStdString();
  const QString& v = r.verilog;
  EXPECT_TRUE(v.contains("module sram_1p_example ("));
  EXPECT_TRUE(v.contains("  input  wire clk,"));
  EXPECT_TRUE(v.contains("  input  wire [9:0] addr,"));
  EXPECT_TRUE(v.contains("  output wire [7:0] dout"));
  const int ifAt = v.indexOf("`ifdef FPGA_MEM");
  const int elseAt = v.indexOf("`else");
  const int endAt = v.indexOf("`endif");
  EXPECT_GT(ifAt, 0);
  EXPECT_GT(elseAt, ifAt);
  EXPECT_GT(endAt, elseAt);
  const QString fpga = v.mid(ifAt, elseAt - ifAt);
  const QString behav = v.mid(elseAt, endAt - elseAt);
  EXPECT_TRUE(fpga.contains("blk_mem_gen u_ip ("));
  EXPECT_TRUE(fpga.contains(".clka (clk)"));
  EXPECT_TRUE(fpga.contains(".ena (en)"));
  EXPECT_TRUE(fpga.contains(".wea (we)"));
  EXPECT_TRUE(fpga.contains(".addra (addr)"));
  EXPECT_TRUE(fpga.contains(".dina (din)"));
  EXPECT_TRUE(fpga.contains(".douta (dout)"));
  EXPECT_FALSE(fpga.contains("always"));
  EXPECT_TRUE(behav.contains("reg [7:0] mem [0:1023];"));
  EXPECT_TRUE(behav.contains("always @(posedge clk) begin"));
  EXPECT_TRUE(behav.contains("mem[addr] <= din;"));
  EXPECT_TRUE(behav.contains("dout_r <= mem[addr];"));
  EXPECT_TRUE(behav.contains("assign dout = dout_r;"));
  EXPECT_FALSE(behav.contains("blk_mem_gen"));
}

TEST(MemGen, WriteModesChangeBehaviorModel) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  set(d, "mode options", "WRITE_FIRST");
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  EXPECT_TRUE(r.verilog.contains("dout_r <= din;"));
  d = memtest::sram1p();
  set(d, "mode options", "NO_CHANGE");
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  const QString behav = r.verilog.mid(r.verilog.indexOf("`else"));
  EXPECT_FALSE(behav.contains("dout_r <= din;"));
  EXPECT_TRUE(behav.contains("mem[addr] <= din;"));
  d = memtest::sram1p();
  set(d, "mode options", "READ_FIRST");
  ASSERT_TRUE(mem::buildFromDesign(d, r));
  const QString rf = r.verilog.mid(r.verilog.indexOf("`else"));
  EXPECT_TRUE(rf.contains("dout_r <= mem[addr];"));
  EXPECT_FALSE(rf.contains("dout_r <= din;"));
}

TEST(MemGen, Sram2pSimpleDualPortModel) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::sram2p(), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.verilog.contains("Simple dual-port RAM behavioral model"));
  EXPECT_TRUE(r.verilog.contains("always @(posedge clka) begin"));
  EXPECT_TRUE(r.verilog.contains("always @(posedge clkb) begin"));
  EXPECT_TRUE(r.verilog.contains("mem[addra] <= dina;"));
  EXPECT_TRUE(r.verilog.contains("dout_r <= mem[addrb];"));
  EXPECT_TRUE(r.verilog.contains("assign doutb = dout_r;"));
  EXPECT_TRUE(r.verilog.contains(".clkb (clkb)"));
  EXPECT_TRUE(r.verilog.contains(".doutb (doutb)"));
}
