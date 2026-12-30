#include <gtest/gtest.h>
#include <QString>
#include "stub_test_util.h"

namespace {
stub::GenOptions defaultOptions(const stub::StubDesign& d) {
  stub::GenOptions opt;
  opt.clock = d.autoClock;
  opt.reset = d.autoReset;
  opt.resetActiveLow = d.autoResetActiveLow;
  opt.outputs = d.outputs;
  opt.sourceLabel = "video_apb.v";
  return opt;
}
}  // namespace

TEST(StubGen, ApbOutputsAndVideoFf) {
  const QString text = stubtest::fixtureText("video_apb.v");
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(text, d)) << d.error.toStdString();
  stub::classifyDefaults(d);
  const QString code = stub::generateStub(d, defaultOptions(d));
  EXPECT_TRUE(code.contains("assign pready = 1'b1;")) << code.toStdString();
  EXPECT_TRUE(code.contains("assign pslverr = 1'b0;"));
  EXPECT_TRUE(code.contains("prdata = {32{1'b0}};"));
  EXPECT_TRUE(code.contains("assign status_o = {18{1'b0}};"));
  EXPECT_TRUE(code.contains("reg [DATA_W-1:0] data_o_q;"));
  EXPECT_TRUE(code.contains("reg de_o_q;"));
  EXPECT_TRUE(code.contains("reg [7:0] rgb_o_q;"));
  EXPECT_TRUE(code.contains("always @(posedge clk or negedge rst_n) begin"));
  EXPECT_TRUE(code.contains("if (!rst_n) data_o_q <= {8{1'b0}};"));
  EXPECT_TRUE(code.contains("else data_o_q <= data_i;"));
  EXPECT_TRUE(code.contains("assign data_o = data_o_q;"));
  EXPECT_TRUE(code.contains("de_o_q <= de_i;"));
  EXPECT_TRUE(code.contains("rgb_o_q <= rgb_i;"));
  EXPECT_TRUE(code.contains("// Source: video_apb.v"));
  EXPECT_FALSE(code.contains("unused_w"));
  EXPECT_FALSE(code.contains("assign pready = psel"));
  EXPECT_TRUE(code.contains("module video_apb #("));
}

TEST(StubGen, NonAnsiActiveHighResetKeepsHeader) {
  const QString text = stubtest::fixtureText("simple_comb.v");
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(text, d)) << d.error.toStdString();
  stub::classifyDefaults(d);
  const QString code = stub::generateStub(d, defaultOptions(d));
  EXPECT_TRUE(code.contains("module simple_comb ("));
  EXPECT_TRUE(code.contains("parameter BUS_W = 4;"));
  EXPECT_TRUE(code.contains("assign y = 1'b0;"));
  EXPECT_TRUE(code.contains("assign bus_o = {4{1'b0}};"));
  EXPECT_FALSE(code.contains("a & b"));
}

TEST(StubGen, FfWithoutResetAndActiveHighReset) {
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(stubtest::fixtureText("video_apb.v"), d));
  stub::classifyDefaults(d);
  stub::GenOptions opt = defaultOptions(d);
  opt.reset.clear();
  QString code = stub::generateStub(d, opt);
  EXPECT_TRUE(code.contains("always @(posedge clk) begin"));
  EXPECT_FALSE(code.contains("negedge rst_n"));
  opt.reset = "rst_n";
  opt.resetActiveLow = false;
  code = stub::generateStub(d, opt);
  EXPECT_TRUE(code.contains("always @(posedge clk or posedge rst_n)"));
  EXPECT_TRUE(code.contains("if (rst_n) data_o_q <= {8{1'b0}};"));
}
