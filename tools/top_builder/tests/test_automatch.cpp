#include <gtest/gtest.h>
#include "automatch_util.h"

using amtest::blank;
using amtest::module;

TEST(AutoMatch, OutputAndInputsBecomeWire) {
  QVector<top::ModuleSource> mods = {
      module(1, "src", {blank(2, "output", "8", "y")}),
      module(2, "dst", {blank(2, "input", "8", "y")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 2);
  EXPECT_EQ(s.unresolved, 0);
  EXPECT_EQ(mods[0].rows[0].topNet, QString("y"));
  EXPECT_EQ(mods[0].rows[0].topType, QString("wire"));
  EXPECT_EQ(mods[1].rows[0].topType, QString("wire"));
}

TEST(AutoMatch, SingleInstanceInputAndOutput) {
  QVector<top::ModuleSource> mods = {module(1, "only", {
      blank(2, "input", "4", "din"), blank(3, "output", "1", "dout")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 2);
  EXPECT_EQ(mods[0].rows[0].topType, QString("input"));
  EXPECT_EQ(mods[0].rows[1].topType, QString("output"));
}

TEST(AutoMatch, SharedInputsWithSingleDriverWire) {
  QVector<top::ModuleSource> mods = {
      module(1, "src", {blank(2, "output", "8", "bus")}),
      module(2, "a", {blank(2, "input", "8", "bus")}),
      module(3, "b", {blank(3, "input", "8", "bus")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 3);
  EXPECT_EQ(s.unresolved, 0);
}

TEST(AutoMatch, CaseDifferingSignalsAreDistinct) {
  QVector<top::ModuleSource> mods = {module(1, "a", {
      blank(2, "input", "8", "Data"), blank(3, "output", "8", "data")})};
  const top::AutoMatchSummary s = top::applyAutoMatch(mods);
  EXPECT_EQ(s.matched, 2);
  EXPECT_EQ(s.unresolved, 0);
  EXPECT_EQ(mods[0].rows[0].topNet, QString("Data"));
  EXPECT_EQ(mods[0].rows[1].topNet, QString("data"));
  EXPECT_EQ(mods[0].rows[0].topType, QString("input"));
  EXPECT_EQ(mods[0].rows[1].topType, QString("output"));
}
