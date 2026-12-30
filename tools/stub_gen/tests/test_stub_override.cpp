#include <gtest/gtest.h>
#include <QString>
#include "stub_test_util.h"

namespace {
stub::StubDesign videoDesign() {
  stub::StubDesign d;
  stub::parseModule(stubtest::fixtureText("video_apb.v"), d);
  stub::classifyDefaults(d);
  return d;
}
stub::OutputSetting* setting(stub::StubDesign& d, const QString& port) {
  for (stub::OutputSetting& s : d.outputs) {
    if (s.port == port) { return &s; }
  }
  return nullptr;
}
}  // namespace

TEST(StubOverride, ManualModesChangeGeneratedCode) {
  stub::StubDesign d = videoDesign();
  ASSERT_TRUE(d.ok);
  setting(d, "data_o")->mode = stub::Mode::Zero;
  setting(d, "pready")->mode = stub::Mode::Zero;
  setting(d, "status_o")->mode = stub::Mode::One;
  setting(d, "de_o")->mode = stub::Mode::Direct;
  stub::GenOptions opt;
  opt.clock = "clk";
  opt.reset = "rst_n";
  opt.resetActiveLow = true;
  opt.outputs = d.outputs;
  const QString code = stub::generateStub(d, opt);
  EXPECT_TRUE(code.contains("assign data_o = {8{1'b0}};"));
  EXPECT_TRUE(code.contains("assign pready = 1'b0;"));
  EXPECT_TRUE(code.contains("assign de_o = de_i;"));
  EXPECT_TRUE(code.contains("assign status_o = {{17{1'b0}}, 1'b1};"));
  EXPECT_FALSE(code.contains("data_o_q"));
  EXPECT_FALSE(code.contains("de_o_q"));
}

TEST(StubOverride, ManualSourceInputOverride) {
  stub::StubDesign d = videoDesign();
  ASSERT_TRUE(d.ok);
  setting(d, "data_o")->mode = stub::Mode::Ff1Clk;
  setting(d, "data_o")->sourceInput = "rgb_i";
  stub::GenOptions opt;
  opt.clock = "clk";
  opt.reset = "rst_n";
  opt.outputs = d.outputs;
  const QString code = stub::generateStub(d, opt);
  EXPECT_TRUE(code.contains("data_o_q <= rgb_i;"));
  EXPECT_FALSE(code.contains("data_o_q <= data_i;"));
}

TEST(StubOverride, MissingClockFallsBackToZeroWithNote) {
  stub::StubDesign d = videoDesign();
  ASSERT_TRUE(d.ok);
  stub::GenOptions opt;
  opt.outputs = d.outputs;
  const QString code = stub::generateStub(d, opt);
  EXPECT_TRUE(code.contains(
      "// data_o: clock/source not selected -> fixed 0"));
  EXPECT_TRUE(code.contains("assign data_o = {8{1'b0}};"));
  EXPECT_FALSE(code.contains("data_o_q"));
  EXPECT_TRUE(code.contains("assign pready = 1'b1;"));
}

TEST(StubOverride, MissingSourceFallsBackToZero) {
  stub::StubDesign d = videoDesign();
  ASSERT_TRUE(d.ok);
  setting(d, "data_o")->sourceInput.clear();
  stub::GenOptions opt;
  opt.clock = "clk";
  opt.outputs = d.outputs;
  const QString code = stub::generateStub(d, opt);
  EXPECT_TRUE(code.contains("assign data_o = {8{1'b0}};"));
}
