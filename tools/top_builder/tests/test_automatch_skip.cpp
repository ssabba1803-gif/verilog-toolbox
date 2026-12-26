#include <gtest/gtest.h>
#include "automatch_util.h"

using amtest::blank;
using amtest::module;

TEST(AutoMatchSkip, WidthMismatchIsSkippedWithNote) {
  QVector<top::ModuleSource> mods = {
      module(1, "a", {blank(2, "output", "8", "bus")}),
      module(2, "b", {blank(2, "input", "4", "bus")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 0);
  EXPECT_EQ(s.unresolved, 2);
  ASSERT_FALSE(s.notes.isEmpty());
  EXPECT_TRUE(s.notes.first().contains("Bit Depth"));
  EXPECT_TRUE(mods[0].rows[0].topNet.isEmpty());
}

TEST(AutoMatchSkip, MultiDriverSkipped) {
  QVector<top::ModuleSource> mods = {
      module(1, "a", {blank(2, "output", "8", "bus")}),
      module(2, "b", {blank(2, "output", "8", "bus")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 0);
  EXPECT_EQ(s.unresolved, 2);
  EXPECT_TRUE(s.notes.first().contains("드라이버"));
}

TEST(AutoMatchSkip, SameInstanceInOutSkipped) {
  QVector<top::ModuleSource> mods = {module(1, "a", {
      blank(2, "input", "8", "dup"), blank(3, "output", "8", "dup")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 0);
  EXPECT_EQ(s.unresolved, 2);
  EXPECT_TRUE(s.notes.first().contains("같은 인스턴스"));
}

TEST(AutoMatchSkip, MultipleInputsWithoutOutputSkipped) {
  QVector<top::ModuleSource> mods = {
      module(1, "a", {blank(2, "input", "8", "sig")}),
      module(2, "b", {blank(2, "input", "8", "sig")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 0);
  EXPECT_EQ(s.unresolved, 2);
  EXPECT_TRUE(s.notes.first().contains("output 없이"));
}

TEST(AutoMatchSkip, ExistingDifferentValueSkipsBlanks) {
  QVector<top::ModuleSource> mods = {
      module(1, "a", {testutil::makeRow(2, "output", "8", "y", "other",
                                        "wire")}),
      module(2, "b", {blank(2, "input", "8", "y")})};
  mods[0].rows[0].autoFill = false;
  amtest::validateFilled(mods);
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 0);
  EXPECT_EQ(s.unresolved, 1);
  EXPECT_TRUE(s.notes.first().contains("건너뜀"));
  EXPECT_EQ(mods[0].rows[0].topNet, QString("other"));
}
