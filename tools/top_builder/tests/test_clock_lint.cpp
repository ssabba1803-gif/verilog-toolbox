#include <gtest/gtest.h>
#include "validator/ClockResetLint.h"
#include "test_util.h"

namespace {

QVector<top::ModuleSource> oneModule(const QVector<top::InputRow>& rows) {
  QVector<top::SourceError> errors;
  return {testutil::makeModule(1, "m1", rows, errors)};
}

bool hasMessage(const QVector<top::LintWarning>& ws, const QString& needle) {
  for (const top::LintWarning& w : ws) {
    if (w.toText().contains(needle)) { return true; }
  }
  return false;
}

}  // namespace

TEST(ClockResetLint, NamePatterns) {
  EXPECT_TRUE(top::isClockName("sys_clk"));
  EXPECT_TRUE(top::isClockName("CLOCK_50"));
  EXPECT_FALSE(top::isClockName("data_in"));
  EXPECT_TRUE(top::isResetName("rst_n"));
  EXPECT_TRUE(top::isResetName("PRESETn"));
  EXPECT_TRUE(top::isResetName("sys_reset"));
  EXPECT_FALSE(top::isResetName("result"));
}

TEST(ClockResetLint, NormalSingleClockResetHasNoWarnings) {
  const auto mods = oneModule({
      testutil::makeRow(2, "input", "1", "clk", "clk_sys", "input"),
      testutil::makeRow(3, "input", "1", "rst_n", "rst_n", "input"),
      testutil::makeRow(4, "input", "8", "din", "din", "input"),
      testutil::makeRow(5, "output", "8", "dout", "dout", "output")});
  EXPECT_TRUE(top::checkClockResetLint(mods).isEmpty());
}

TEST(ClockResetLint, MixedClockAndResetNetsPerInstance) {
  const auto mods = oneModule({
      testutil::makeRow(2, "input", "1", "clk_a", "clk_a", "input"),
      testutil::makeRow(3, "input", "1", "clk_b", "clk_b", "input"),
      testutil::makeRow(4, "input", "1", "rst_n", "rst_n", "input"),
      testutil::makeRow(5, "input", "1", "rst_sys", "rst_sys", "input")});
  const auto ws = top::checkClockResetLint(mods);
  EXPECT_TRUE(hasMessage(ws, "서로 다른 클럭 네트"));
  EXPECT_TRUE(hasMessage(ws, "서로 다른 리셋 네트"));
  EXPECT_TRUE(hasMessage(ws, "CDC 검사를 대신하지 않습니다"));
}

TEST(ClockResetLint, ClockConnectedToNcOrConstant) {
  const auto ncMods = oneModule({
      testutil::makeRow(2, "input", "1", "clk", "NC", "")});
  EXPECT_TRUE(hasMessage(top::checkClockResetLint(ncMods), "NC에 연결"));
  const auto constMods = oneModule({
      testutil::makeRow(3, "input", "1", "rst_n", "1'b0", "const")});
  EXPECT_TRUE(hasMessage(top::checkClockResetLint(constMods),
                         "상수(1'b0)에 고정"));
}

TEST(ClockResetLint, ClockDrivenByOutputPortIsWarned) {
  const auto mods = oneModule({
      testutil::makeRow(2, "output", "1", "clk_out", "clk_out", "output")});
  const auto ws = top::checkClockResetLint(mods);
  EXPECT_TRUE(hasMessage(ws, "output에 연결되어 있습니다"));
}
