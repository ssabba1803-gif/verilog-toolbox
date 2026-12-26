#include <gtest/gtest.h>
#include "validator/NetValidator.h"
#include "test_util.h"

TEST(ConnTypes, InputNetDrivenBySubmoduleOutputIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "input", "8", "d", "cfg", "input")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "output", "8", "q", "cfg", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", a, errors),
      testutil::makeModule(2, "m2", b, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "output이 물려"));
}

TEST(ConnTypes, OutputNetNeedsExactlyOneDriver) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "input", "8", "d", "dout", "output")};
  top::validateNets({testutil::makeModule(1, "m1", a, errors)}, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "드라이버"));

  QVector<top::SourceError> errors2;
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "output", "8", "q", "dout", "output")};
  QVector<top::InputRow> c = {
      testutil::makeRow(2, "output", "8", "r", "dout", "output")};
  const QVector<top::ModuleSource> mods2 = {
      testutil::makeModule(1, "m1", b, errors2),
      testutil::makeModule(2, "m2", c, errors2)};
  top::validateNets(mods2, errors2);
  EXPECT_TRUE(testutil::hasErrorContaining(errors2, "다중 드라이버"));

  QVector<top::SourceError> errors3;
  QVector<top::InputRow> d = {
      testutil::makeRow(2, "output", "8", "q", "dout", "output")};
  top::validateNets({testutil::makeModule(1, "m1", d, errors3)}, errors3);
  EXPECT_TRUE(errors3.isEmpty());
}

TEST(ConnTypes, NcAndConstRowsAreNotNets) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "1", "flag", "NC", ""),
      testutil::makeRow(3, "input", "4", "mode", "4'hF", "const")};
  const top::NetCheckOutput out =
      top::validateNets({testutil::makeModule(1, "m1", a, errors)}, errors);
  EXPECT_TRUE(errors.isEmpty());
  EXPECT_TRUE(out.nets.isEmpty());
  EXPECT_TRUE(out.params.isEmpty());
}

TEST(ConnTypes, CollectsParametersInOrder) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "input", "WIDTH+OFFSET", "a", "p1", "input"),
      testutil::makeRow(3, "input", "datawith*2", "b", "p2", "input"),
      testutil::makeRow(4, "input", "WIDTH", "c", "p3", "input")};
  const top::NetCheckOutput out =
      top::validateNets({testutil::makeModule(1, "m1", a, errors)}, errors);
  ASSERT_EQ(out.params.size(), 3);
  EXPECT_EQ(out.params.at(0), QString("WIDTH"));
  EXPECT_EQ(out.params.at(1), QString("OFFSET"));
  EXPECT_EQ(out.params.at(2), QString("datawith"));
}
