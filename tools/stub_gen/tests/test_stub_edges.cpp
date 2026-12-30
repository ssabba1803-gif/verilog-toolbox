#include <gtest/gtest.h>
#include <QString>
#include "stub_test_util.h"

namespace {
stub::StubDesign parsed(const QString& text) {
  stub::StubDesign d;
  if (!stub::parseModule(text, d)) { return d; }
  stub::classifyDefaults(d);
  return d;
}
stub::GenOptions defaults(const stub::StubDesign& d) {
  stub::GenOptions opt;
  opt.clock = d.autoClock;
  opt.reset = d.autoReset;
  opt.resetActiveLow = d.autoResetActiveLow;
  opt.outputs = d.outputs;
  opt.sourceLabel = "x.v";
  return opt;
}
}  // namespace

TEST(StubEdges, MultiDimPackedPortsKeptAndWide) {
  const stub::StubDesign d = parsed(
      "module md (\n"
      "  input wire clk,\n"
      "  input wire rst_n,\n"
      "  input wire [3:0][7:0] d_i,\n"
      "  output wire [3:0][7:0] d_o\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  const stub::Port* out = stubtest::findPort(d, "d_o");
  ASSERT_NE(out, nullptr);
  EXPECT_EQ(out->range, QString("[3:0][7:0]"));
  EXPECT_EQ(out->widthBits, 32);
  EXPECT_EQ(stubtest::outputMode(d, "d_o"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "d_o"), QString("d_i"));
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("reg [3:0][7:0] d_o_q;")) << code.toStdString();
  EXPECT_TRUE(code.contains("d_o_q <= {32{1'b0}};"));
}

TEST(StubEdges, MacroWidthPreambleKeptAndLiteralUsesMacro) {
  const stub::StubDesign d = parsed(
      "`define DW 8\n"
      "module mw (\n"
      "  input wire clk,\n"
      "  input wire rst_n,\n"
      "  input wire [`DW-1:0] a_i,\n"
      "  output wire [`DW-1:0] a_o,\n"
      "  output wire [0:`DW] b_o\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_EQ(d.preamble, QStringList{"`define DW 8"});
  const stub::Port* ao = stubtest::findPort(d, "a_o");
  ASSERT_NE(ao, nullptr);
  EXPECT_EQ(ao->widthBits, 0);
  EXPECT_EQ(ao->widthExpr, QString("`DW"));
  EXPECT_EQ(stubtest::outputMode(d, "a_o"), stub::Mode::Ff1Clk);
  const QString code = stub::generateStub(d, defaults(d));
  const int preAt = code.indexOf("`define DW 8");
  const int modAt = code.indexOf("module mw");
  EXPECT_GT(preAt, 0);
  EXPECT_LT(preAt, modAt);
  EXPECT_TRUE(code.contains("a_o_q <= {`DW{1'b0}};")) << code.toStdString();
  EXPECT_TRUE(code.contains("assign b_o = {(`DW+1){1'b0}};"));
}

TEST(StubEdges, UnknownParamRangeStillHasWidthLiteral) {
  const stub::StubDesign d = parsed(
      "module up (\n  input wire [WIDTH+1:0] a,\n"
      "  output wire [WIDTH+1:0] y\n);\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  const stub::Port* y = stubtest::findPort(d, "y");
  ASSERT_NE(y, nullptr);
  EXPECT_EQ(y->widthBits, 0);
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains(
      "assign y = {((WIDTH+1)-(0)+1){1'b0}};")) << code.toStdString();
}

TEST(StubEdges, SignedPortPreservedInNonAnsiDecls) {
  const stub::StubDesign d = parsed(
      "module nsg (a, y);\n"
      "  input signed [7:0] a;\n"
      "  output signed [7:0] y;\n"
      "endmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  const stub::Port* a = stubtest::findPort(d, "a");
  ASSERT_NE(a, nullptr);
  EXPECT_TRUE(a->isSigned);
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("  input signed [7:0] a;")) << code.toStdString();
  EXPECT_TRUE(code.contains("  output signed [7:0] y;"));
}

TEST(StubEdges, CrLfHeaderNormalized) {
  const stub::StubDesign d = parsed(
      "module crlf (\r\n  input wire clk,\r\n  input wire rst,\r\n"
      "  input wire a,\r\n  output wire y\r\n);\r\n"
      "  assign y = a;\r\nendmodule\r\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_FALSE(d.headerText.contains(QLatin1Char('\r')));
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_FALSE(code.contains(QLatin1Char('\r')));
}

TEST(StubEdges, NoOutputModuleGeneratesHeaderOnly) {
  const stub::StubDesign d = parsed(
      "module noout (input wire clk, input wire rst_n, input wire a);\n"
      "endmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_TRUE(d.outputs.isEmpty());
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("endmodule"));
  EXPECT_FALSE(code.contains("assign"));
}

TEST(StubEdges, NonAnsiHeaderParameterOverride) {
  const stub::StubDesign d = parsed(
      "module na #(parameter W = 4, parameter D = 2) (a, y);\n"
      "  input [W-1:0] a;\n"
      "  output [W-1:0] y;\n"
      "endmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_FALSE(d.ansi);
  const stub::Port* y = stubtest::findPort(d, "y");
  ASSERT_NE(y, nullptr);
  EXPECT_EQ(y->widthBits, 4);
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("module na #(parameter W = 4,"));
  EXPECT_TRUE(code.contains("assign y = {4{1'b0}};"));
}

TEST(StubEdges, ResetlessClockOnlyFfHasNoResetBranch) {
  const stub::StubDesign d = parsed(
      "module nf (input wire clk_i, input wire a_i, output wire a_o);\n"
      "endmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_EQ(d.autoClock, QString("clk_i"));
  EXPECT_TRUE(d.autoReset.isEmpty());
  EXPECT_EQ(stubtest::outputMode(d, "a_o"), stub::Mode::Ff1Clk);
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("always @(posedge clk_i) begin"));
  EXPECT_FALSE(code.contains("or negedge"));
  EXPECT_FALSE(code.contains("or posedge"));
}
