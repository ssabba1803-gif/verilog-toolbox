#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "r6_tb_util.h"

using namespace r6tb;

TEST(TbCornerR6, CombinationalAndParamWidths) {
  tb::TbDesign comb;
  comb.moduleName = "comb";
  comb.ports << mk("a", "input") << mk("b", "input")
             << mk("y", "output");
  const tb::TbGenResult rc =
      tb::TbGenerator::generate(comb, tb::TbGenOptions());
  ASSERT_TRUE(rc.ok);
  EXPECT_TRUE(rc.clockName.isEmpty());
  EXPECT_TRUE(rc.resetName.isEmpty());
  EXPECT_TRUE(rc.code.contains("reg tb_clk;"));
  EXPECT_TRUE(rc.code.contains("#(CLK_PERIOD * 4);"));
  tb::TbDesign pd;
  ASSERT_TRUE(parseTemp(
      "module pdut #(parameter WIDTH = 16, parameter DEPTH = 4) (\n"
      "  input clk, input rst_n, input [WIDTH-1:0] din,\n"
      "  input [$clog2(DEPTH)-1:0] addr, output [WIDTH-1:0] dout);\n"
      "  assign dout = din;\nendmodule\n", pd));
  const tb::TbGenResult rp =
      tb::TbGenerator::generate(pd, tb::TbGenOptions());
  ASSERT_TRUE(rp.ok) << rp.error.toStdString();
  EXPECT_TRUE(rp.code.contains("reg [15:0] din;"));
  EXPECT_TRUE(rp.code.contains("reg [1:0] addr;"));
  EXPECT_TRUE(rp.code.contains("wire [15:0] dout;"));
  EXPECT_FALSE(rp.code.contains("parameter clog2"));
  EXPECT_FALSE(rp.code.contains("parameter WIDTH"));
}
