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

TEST(StubEdges, VideoSuffixFallbacksAndSafety) {
  const stub::StubDesign d = parsed(
      "module sf (\n"
      "  input wire clk,\n"
      "  input wire rst_n,\n"
      "  input wire de,\n"
      "  input wire [7:0] data,\n"
      "  input wire valid,\n"
      "  output wire de_d,\n"
      "  output wire [7:0] data_q,\n"
      "  output wire data_valid,\n"
      "  output wire de_o\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_EQ(stubtest::outputMode(d, "de_d"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "de_d"), QString("de"));
  EXPECT_EQ(stubtest::outputMode(d, "data_q"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "data_q"), QString("data"));
  EXPECT_EQ(stubtest::outputMode(d, "de_o"), stub::Mode::Ff1Clk);
  EXPECT_EQ(stubtest::outputSource(d, "de_o"), QString("de"));
  EXPECT_EQ(stubtest::outputMode(d, "data_valid"), stub::Mode::Zero);
}

TEST(StubEdges, VideoPartnerWidthMismatchIsRejected) {
  const stub::StubDesign d = parsed(
      "module wm (\n"
      "  input wire clk,\n"
      "  input wire [3:0] data_i,\n"
      "  output wire [7:0] data_o\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_EQ(stub::videoPartner("data_o", d.ports), QString());
  EXPECT_EQ(stubtest::outputMode(d, "data_o"), stub::Mode::Zero);
}

TEST(StubEdges, PartnerPrefersExplicitIoPair) {
  const stub::StubDesign d = parsed(
      "module pp (\n"
      "  input wire clk,\n"
      "  input wire de,\n"
      "  input wire de_i,\n"
      "  output wire de_o\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_EQ(stub::videoPartner("de_o", d.ports), QString("de_i"));
}

TEST(StubEdges, FfRegNameAvoidsPortNameCollision) {
  const stub::StubDesign d = parsed(
      "module col (\n"
      "  input wire clk,\n"
      "  input wire a_i,\n"
      "  input wire a_o_q,\n"
      "  output wire a_o\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_EQ(stubtest::outputSource(d, "a_o"), QString("a_i"));
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("reg a_o_q2;")) << code.toStdString();
  EXPECT_TRUE(code.contains("a_o_q2 <= a_i;"));
  EXPECT_TRUE(code.contains("assign a_o = a_o_q2;"));
}

TEST(StubEdges, ApbPreadyCaseInsensitiveAndSuffix) {
  const stub::StubDesign d = parsed(
      "module ap (\n"
      "  input wire clk,\n"
      "  input wire rst_n,\n"
      "  input wire PSEL,\n"
      "  input wire PENABLE,\n"
      "  output wire PREADY,\n"
      "  output wire pready_o,\n"
      "  output wire [31:0] prdata,\n"
      "  output wire PSLVERR\n"
      ");\nendmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  EXPECT_TRUE(d.apbDetected);
  EXPECT_EQ(stubtest::outputMode(d, "PREADY"), stub::Mode::One);
  EXPECT_EQ(stubtest::outputMode(d, "pready_o"), stub::Mode::One);
  EXPECT_EQ(stubtest::outputMode(d, "prdata"), stub::Mode::Zero);
  EXPECT_EQ(stubtest::outputMode(d, "PSLVERR"), stub::Mode::Zero);
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("assign PREADY = 1'b1;"));
  EXPECT_TRUE(code.contains("assign pready_o = 1'b1;"));
  EXPECT_TRUE(code.contains("assign PSLVERR = 1'b0;"));
}

TEST(StubEdges, NonAnsiBodyRegSignedKeepsSigned) {
  const stub::StubDesign d = parsed(
      "module nb (clk, q);\n"
      "  input clk;\n"
      "  output reg signed [7:0] q;\n"
      "endmodule\n");
  ASSERT_TRUE(d.ok) << d.error.toStdString();
  const stub::Port* q = stubtest::findPort(d, "q");
  ASSERT_NE(q, nullptr);
  EXPECT_TRUE(q->isReg);
  EXPECT_TRUE(q->isSigned);
  const QString code = stub::generateStub(d, defaults(d));
  EXPECT_TRUE(code.contains("output reg signed [7:0] q;"))
      << code.toStdString();
}
