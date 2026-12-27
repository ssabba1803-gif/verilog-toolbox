#include <gtest/gtest.h>
#include "r6_tb_util.h"

using namespace r6tb;

TEST(TbCornerR6, MultiClockResetPicksFirstAndOverride) {
  tb::TbDesign d;
  const QString src =
      "module multi(input wire clk_a, input wire clk_b, input wire rst_n,\n"
      "  input wire reset, input wire [7:0] din, output wire [7:0] dout);\n"
      "  assign dout = din;\nendmodule\n";
  ASSERT_TRUE(parseTemp(src, d));
  const tb::TbGenResult a = tb::TbGenerator::generate(d, tb::TbGenOptions());
  ASSERT_TRUE(a.ok) << a.error.toStdString();
  EXPECT_EQ(a.clockName, QString("clk_a"));
  EXPECT_EQ(a.resetName, QString("rst_n"));
  EXPECT_TRUE(a.resetActiveLow);
  EXPECT_TRUE(a.code.contains("always #(CLK_PERIOD/2) clk_a <= ~clk_a;"));
  tb::TbGenOptions opt;
  opt.clockOverride = "clk_b";
  opt.resetOverride = "reset";
  const tb::TbGenResult b = tb::TbGenerator::generate(d, opt);
  ASSERT_TRUE(b.ok) << b.error.toStdString();
  EXPECT_EQ(b.clockName, QString("clk_b"));
  EXPECT_EQ(b.resetName, QString("reset"));
  EXPECT_FALSE(b.resetActiveLow);
  EXPECT_TRUE(b.code.contains("always #(CLK_PERIOD/2) clk_b <= ~clk_b;"));
  EXPECT_TRUE(b.code.contains("reset = 1'b1;"));
}

TEST(TbCornerR6, ResetNamePolarities) {
  struct Case { const char* name; bool low; };
  const Case cases[] = {{"rst", false}, {"rst_n", true},
                        {"nrst", true}, {"resetn", true},
                        {"reset_b", true}, {"aresetn", true},
                        {"RST_N", true}, {"reset_in", false}};
  for (const Case& c : cases) {
    const tb::TbGenResult r =
        tb::TbGenerator::generate(oneReset(c.name), tb::TbGenOptions());
    ASSERT_TRUE(r.ok) << c.name;
    EXPECT_EQ(r.resetActiveLow, c.low) << c.name;
    const QString active = c.low ? "= 1'b0;" : "= 1'b1;";
    EXPECT_TRUE(r.code.contains(QString(c.name) + " " + active)) << c.name;
  }
}

