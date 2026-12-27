#include <gtest/gtest.h>
#include <QTemporaryDir>
#include "api/BypassBuilder.h"

namespace {

QString fixture(const char* name) {
  return QString::fromUtf8(BP_FIXTURE_DIR) + "/" + name;
}

}  // namespace

TEST(BypassVerilog, AnsiHeaderParametersAndPortsAreKept) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromVerilog(fixture("fifo_v.v"), res))
      << res.errorText().toStdString();
  EXPECT_EQ(res.moduleName, QString("fifo_v"));
  EXPECT_EQ(res.outputName, QString("fifo_v_bypass"));
  EXPECT_EQ(res.inputCount, 4);
  EXPECT_EQ(res.outputCount, 3);
  EXPECT_EQ(res.preadyCount, 1);
  EXPECT_TRUE(res.code.contains("module fifo_v_bypass #(\n"
                                "  parameter WIDTH = 8,\n"
                                "  parameter AW = $clog2(WIDTH)\n) ("));
  EXPECT_TRUE(res.code.contains("  input  wire [WIDTH-1:0]  din,"));
  EXPECT_TRUE(res.code.contains("  output wire              PREADY,"));
  EXPECT_TRUE(res.code.contains("  output wire [AW-1:0]     addr"));
  EXPECT_TRUE(res.code.contains("  assign PREADY = 1'b1;"));
  EXPECT_TRUE(res.code.contains("  assign dout = "));
  EXPECT_TRUE(res.code.contains("  assign addr = "));
}

TEST(BypassVerilog, Legacy1995PortsAreRewrittenAsAnsi) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromVerilog(fixture("legacy1995.v"), res))
      << res.errorText().toStdString();
  EXPECT_EQ(res.moduleName, QString("legacy1995"));
  EXPECT_TRUE(res.code.contains("module legacy1995_bypass ("));
  EXPECT_TRUE(res.code.contains("  input clk,\n"));
  EXPECT_TRUE(res.code.contains("  input [7:0] data_in,\n"));
  EXPECT_TRUE(res.code.contains("  output [7:0] data_out,"));
  EXPECT_TRUE(res.code.contains("  output pready"));
  EXPECT_TRUE(res.code.contains("  assign data_out = {8{1'b0}};"));
  EXPECT_TRUE(res.code.contains("  assign valid = 1'b0;"));
  EXPECT_TRUE(res.code.contains("  assign pready = 1'b1;"));
}

TEST(BypassVerilog, InoutPortsAreBlocked) {
  bypass::BypassResult res;
  EXPECT_FALSE(bypass::buildFromVerilog(fixture("inout_mod.v"), res));
  EXPECT_TRUE(res.errorText().contains("[Verilog 코드 수정]"));
  EXPECT_TRUE(res.errorText().contains("inout"));
}

TEST(BypassVerilog, TemplateFromVerilogFillsSixColumns) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromVerilog(fixture("fifo_v.v"), res));
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath("fifo_v_bypass_template.xlsx");
  QString err;
  ASSERT_TRUE(bypass::writeTemplate(path, &res.design, err))
      << err.toStdString();
  bypass::BypassResult back;
  ASSERT_TRUE(bypass::buildFromExcel(path, back))
      << back.errorText().toStdString();
  EXPECT_EQ(back.moduleName, QString("fifo_v"));
  EXPECT_EQ(back.design.ports.size(), res.design.ports.size());
  EXPECT_EQ(back.rules.size(), res.rules.size());
  EXPECT_EQ(back.preadyCount, 1);
}
