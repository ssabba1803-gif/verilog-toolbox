#include <gtest/gtest.h>
#include <QString>
#include "generator/TbGenerator.h"
namespace {

tb::TbPort mkPort(const QString& name, const QString& dir, int width = 1) {
  tb::TbPort p;
  p.name = name;
  p.direction = dir;
  p.width = width;
  p.widthKnown = true;
  return p;
}

tb::TbDesign sampleDesign() {
  tb::TbDesign d;
  d.moduleName = "sample_dut";
  d.ports << mkPort("clk", "input") << mkPort("rst_n", "input")
          << mkPort("din", "input", 8) << mkPort("dout", "output", 8);
  return d;
}
}  // namespace
TEST(TbGenerator, DetectsClockResetAndBuildsSkeleton) {
  const tb::TbGenResult res =
      tb::TbGenerator::generate(sampleDesign(), tb::TbGenOptions());
  ASSERT_TRUE(res.ok) << res.error.toStdString();
  EXPECT_EQ(res.clockName, QStringLiteral("clk"));
  EXPECT_EQ(res.resetName, QStringLiteral("rst_n"));
  EXPECT_TRUE(res.resetActiveLow);
  const QString& c = res.code;
  EXPECT_TRUE(c.contains("`timescale 1ns/1ps"));
  EXPECT_TRUE(c.contains("module tb_sample_dut;"));
  EXPECT_TRUE(c.contains("parameter CLK_PERIOD = 10;"));
  EXPECT_TRUE(c.contains("reg clk;"));
  EXPECT_TRUE(c.contains("reg rst_n;"));
  EXPECT_TRUE(c.contains("reg [7:0] din;"));
  EXPECT_TRUE(c.contains("wire [7:0] dout;"));
  EXPECT_TRUE(c.contains("sample_dut dut ("));
  EXPECT_TRUE(c.contains(".clk(clk)"));
  EXPECT_TRUE(c.contains("always #(CLK_PERIOD/2) clk <= ~clk;"));
  EXPECT_TRUE(c.contains("rst_n = 1'b0;"));
  EXPECT_TRUE(c.contains("rst_n = 1'b1;"));
  EXPECT_TRUE(c.contains("task apply_reset;"));
  EXPECT_TRUE(c.contains("task wait_cycles;"));
  EXPECT_TRUE(c.contains("$dumpfile(\"tb_sample_dut.vcd\");"));
  EXPECT_TRUE(c.contains("$dumpvars(0, tb_sample_dut);"));
  EXPECT_TRUE(c.contains("endmodule"));
}
TEST(TbGenerator, ActiveHighResetAndNoClockFallback) {
  tb::TbDesign d;
  d.moduleName = "m";
  d.ports << mkPort("rst", "input") << mkPort("q", "output");
  const tb::TbGenResult res = tb::TbGenerator::generate(d, tb::TbGenOptions());
  ASSERT_TRUE(res.ok);
  EXPECT_FALSE(res.resetActiveLow);
  EXPECT_TRUE(res.code.contains("rst = 1'b1;"));
  EXPECT_TRUE(res.code.contains("rst = 1'b0;"));
  EXPECT_TRUE(res.code.contains("reg tb_clk;"));
  EXPECT_TRUE(res.code.contains("always #(CLK_PERIOD/2) tb_clk <= ~tb_clk;"));
  EXPECT_TRUE(res.code.contains("repeat (n) @(posedge tb_clk);"));
}
TEST(TbGenerator, SymbolicWidthUsesParameterDefault) {
  tb::TbDesign d;
  d.moduleName = "w";
  tb::TbPort din = mkPort("din", "input");
  din.widthKnown = false;
  din.widthExpr = "WIDTH";
  d.ports << mkPort("clk", "input") << din << mkPort("dout", "output");
  d.addParametersFrom(din.widthExpr);
  const tb::TbGenResult res = tb::TbGenerator::generate(d, tb::TbGenOptions());
  ASSERT_TRUE(res.ok);
  EXPECT_TRUE(res.code.contains("parameter WIDTH = 8;"));
  EXPECT_TRUE(res.code.contains("reg [WIDTH-1:0] din;"));
  EXPECT_TRUE(res.code.contains("wire dout;"));
}
TEST(TbGenerator, BadClockOrResetOverrideShowsSettingsError) {
  tb::TbGenOptions opt;
  opt.clockOverride = "nope";
  const tb::TbGenResult bad = tb::TbGenerator::generate(sampleDesign(), opt);
  EXPECT_FALSE(bad.ok);
  EXPECT_TRUE(bad.error.contains("[설정 확인]"));
  EXPECT_TRUE(bad.error.contains("nope"));
  EXPECT_TRUE(bad.error.contains("해결:"));
  tb::TbGenOptions opt2;
  opt2.resetOverride = "dout";
  const tb::TbGenResult bad2 =
      tb::TbGenerator::generate(sampleDesign(), opt2);
  EXPECT_FALSE(bad2.ok);
  EXPECT_TRUE(bad2.error.contains("[설정 확인]"));
}
