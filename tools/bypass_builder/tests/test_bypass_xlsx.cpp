#include <gtest/gtest.h>
#include <QString>
#include "api/BypassBuilder.h"

namespace {
QString fixture(const char* name) {
  return QString::fromUtf8(BP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(BypassXlsx, FiveColumnExcelStillWorks) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(fixture("fifo_ports.xlsx"), res))
      << res.errorText().toStdString();
  EXPECT_EQ(res.moduleName, QString("fifo"));
  EXPECT_EQ(res.outputName, QString("fifo_bypass"));
  EXPECT_EQ(res.inputCount, 3);
  EXPECT_EQ(res.outputCount, 3);
  EXPECT_EQ(res.directCount, 0);
  EXPECT_EQ(res.preadyCount, 1);
  EXPECT_EQ(res.zeroCount, 2);
  EXPECT_TRUE(res.code.contains("module fifo_bypass ("));
  EXPECT_TRUE(res.code.contains("  assign dout = {8{1'b0}};"));
  EXPECT_TRUE(res.code.contains("  assign pready = 1'b1;"));
  EXPECT_TRUE(res.code.contains("  assign valid = 1'b0;"));
}

TEST(BypassXlsx, SixColumnBypassRulesAndFormatting) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(fixture("fifo6_bypass.xlsx"), res))
      << res.errorText().toStdString();
  EXPECT_EQ(res.directCount, 1);
  EXPECT_EQ(res.preadyCount, 1);
  EXPECT_EQ(res.constCount, 4);
  EXPECT_EQ(res.zeroCount, 1);
  EXPECT_TRUE(res.code.contains("  assign dout = din;"));
  EXPECT_TRUE(res.code.contains("  assign pready = 1'b1;"));
  EXPECT_TRUE(res.code.contains("  assign mval = 4'b1010;"));
  EXPECT_TRUE(res.code.contains("  assign hexv = 8'hFF;"));
  EXPECT_TRUE(res.code.contains("  assign decv = 8'h2A;"));
  EXPECT_TRUE(res.code.contains("  assign flag = 1'b1;"));
  EXPECT_TRUE(res.code.contains("  assign zero4 = {4{1'b0}};"));
  EXPECT_TRUE(res.code.contains("  input [7:0] din,"));
  EXPECT_TRUE(res.code.contains("  output [3:0] zero4"));
}

TEST(BypassXlsx, ParameterWidthsArePreserved) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(fixture("wparam_bypass.xlsx"), res))
      << res.errorText().toStdString();
  ASSERT_EQ(res.design.parameters.size(), 1);
  EXPECT_EQ(res.design.parameters.at(0), QString("WIDTH"));
  EXPECT_TRUE(res.code.contains("module wparam_bypass #(\n"
                                "  parameter WIDTH = 8\n) ("));
  EXPECT_TRUE(res.code.contains("  input [WIDTH-1:0] din,"));
  EXPECT_TRUE(res.code.contains("  assign dout = din;"));
  EXPECT_TRUE(res.code.contains("  assign outc = 8'hFF;"));
  EXPECT_TRUE(res.code.contains("  assign outz = {WIDTH{1'b0}};"));
}
