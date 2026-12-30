#include <gtest/gtest.h>
#include <QString>
#include "lint_dump_util.h"
#include "stub_test_util.h"

namespace {
stub::GenOptions optsFor(const stub::StubDesign& d, const char* label) {
  stub::GenOptions opt;
  opt.clock = d.autoClock;
  opt.reset = d.autoReset;
  opt.resetActiveLow = d.autoResetActiveLow;
  opt.outputs = d.outputs;
  opt.sourceLabel = label;
  return opt;
}
}  // namespace

TEST(StubLintDump, VideoApbStub) {
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(stubtest::fixtureText("video_apb.v"), d));
  stub::classifyDefaults(d);
  const QString code = stub::generateStub(d, optsFor(d, "video_apb.v"));
  EXPECT_TRUE(stubgenlint::dumpModule("video_apb_stub", code));
}

TEST(StubLintDump, SimpleCombStub) {
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(stubtest::fixtureText("simple_comb.v"), d));
  stub::classifyDefaults(d);
  const QString code = stub::generateStub(d, optsFor(d, "simple_comb.v"));
  EXPECT_TRUE(stubgenlint::dumpModule("simple_comb_stub", code));
}
