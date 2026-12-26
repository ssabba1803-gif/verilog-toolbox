#include <gtest/gtest.h>
#include "validator/NetValidator.h"
#include "test_util.h"

TEST(ConnRules, CrossNameWireConnectsOutputToInput) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "8", "y", "mid", "wire")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "src", a, errors),
      testutil::makeModule(2, "dst", b, errors)};
  const top::NetCheckOutput out = top::validateNets(mods, errors);
  EXPECT_TRUE(errors.isEmpty());
  ASSERT_EQ(out.nets.size(), 1);
  EXPECT_EQ(out.nets.first().topType, QString("wire"));
  EXPECT_EQ(out.nets.first().uses.size(), 2);
}

TEST(ConnRules, WidthMismatchIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "8", "y", "mid", "wire")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "input", "16", "d", "mid", "wire")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "src", a, errors),
      testutil::makeModule(2, "dst", b, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "Bit Depth가"));
}

TEST(ConnRules, TopTypeMismatchIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "8", "y", "mid", "wire")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "input", "8", "d", "mid", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "src", a, errors),
      testutil::makeModule(2, "dst", b, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "Top Type이"));
}

TEST(ConnRules, DanglingWireIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "8", "y", "mid", "wire")};
  top::validateNets({testutil::makeModule(1, "src", a, errors)}, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "로드"));

  QVector<top::SourceError> errors2;
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire")};
  top::validateNets({testutil::makeModule(1, "dst", b, errors2)}, errors2);
  EXPECT_TRUE(testutil::hasErrorContaining(errors2, "드라이버"));
}

TEST(ConnRules, MultiDriverWireIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "8", "y", "mid", "wire")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "output", "8", "q", "mid", "wire")};
  QVector<top::InputRow> c = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", a, errors),
      testutil::makeModule(2, "m2", b, errors),
      testutil::makeModule(3, "m3", c, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "다중 드라이버"));
}
