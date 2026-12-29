#include <gtest/gtest.h>
#include <QFile>
#include "SimTools.h"
#include "fpga_util.h"

namespace {

void writeText(const QString& path, const QString& text) {
  QFile f(path);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write(text.toUtf8());
}

QString offTb() {
  return QStringLiteral(
      "module tb;\n"
      "  reg clk, rstn, PRESETn;\n"
      "  reg [7:0] MS_ctrl;\n"
      "  wire [7:0] y_out;\n"
      "  fpga_top u (.clk(clk), .rstn(rstn), .PRESETn(PRESETn),\n"
      "              .MS_ctrl(MS_ctrl), .y_out(y_out));\n"
      "  initial begin\n"
      "    clk = 0; rstn = 0; PRESETn = 0; MS_ctrl = 0;\n"
      "    #10 $display(\"PASS_OFF\"); $finish;\n"
      "  end\n"
      "endmodule\n");
}

QString onTb() {
  return QStringLiteral(
      "module tb;\n"
      "  reg clk, rstn, PRESETn;\n"
      "  wire [7:0] y_out;\n"
      "  integer ok;\n"
      "  fpga_top u (.clk(clk), .rstn(rstn), .PRESETn(PRESETn),\n"
      "              .y_out(y_out));\n"
      "  initial begin\n"
      "    ok = 1; clk = 0; rstn = 1; PRESETn = 1;\n"
      "    #1 rstn = 0; PRESETn = 0;\n"
      "    #1 rstn = 1; PRESETn = 1;\n"
      "    #1;\n"
      "    if (u.rstn1 !== 1'b0 || u.rstn4 !== 1'b0) ok = 0;\n"
      "    if (u.PRESETn1 !== 1'b0 || u.PRESETn2 !== 1'b0) ok = 0;\n"
      "    clk = 1;\n"
      "    #1;\n"
      "    if (u.rstn1 !== 1'b1 || u.rstn4 !== 1'b1) ok = 0;\n"
      "    if (u.PRESETn1 !== 1'b1 || u.PRESETn2 !== 1'b1) ok = 0;\n"
      "    if (ok) $display(\"PASS_ON\"); else $display(\"FAIL_ON\");\n"
      "    $finish;\n"
      "  end\n"
      "endmodule\n");
}

void runSim(const QString& dir, const QString& tbText, bool fpga,
            bool* ok, QString* out) {
  writeText(dir + "/tb.v", tbText);
  const toolbox::SimTools tools = toolbox::locateSimTools();
  QStringList args = {"-g2001", "-o", dir + "/sim.out", dir + "/fpga_top.v",
                      dir + "/cam.v", dir + "/tb.v"};
  if (fpga) { args.prepend("-DUSE_FPGA"); }
  const toolbox::SimProcResult comp = toolbox::runSimProcess(
      tools.iverilog, args, dir, 30000);
  *out = comp.output;
  *ok = false;
  if (!comp.ok) { return; }
  const toolbox::SimProcResult run = toolbox::runSimProcess(
      tools.vvp, {dir + "/sim.out"}, dir, 30000);
  *out = run.output;
  *ok = run.ok;
}

}  // namespace

TEST(FpgaSim, OffAndOnCompileAndDelayOneClock) {
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (!tools.ok) { GTEST_SKIP() << "iverilog/vvp 없음"; }
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const top::BuildResult res =
      fpgatest::build(tmp, fpgatest::header(), fpgatest::baseRows());
  ASSERT_TRUE(res.ok) << res.errors.first().toText().toStdString();
  writeText(tmp.filePath("fpga_top.v"), res.code);
  writeText(tmp.filePath("cam.v"), fpgatest::camStub());
  bool okOff = false;
  QString outOff;
  runSim(tmp.path(), offTb(), false, &okOff, &outOff);
  EXPECT_TRUE(okOff) << outOff.toStdString();
  EXPECT_TRUE(outOff.contains("PASS_OFF")) << outOff.toStdString();
  bool okOn = false;
  QString outOn;
  runSim(tmp.path(), onTb(), true, &okOn, &outOn);
  EXPECT_TRUE(okOn) << outOn.toStdString();
  EXPECT_TRUE(outOn.contains("PASS_ON")) << outOn.toStdString();
#endif
}
