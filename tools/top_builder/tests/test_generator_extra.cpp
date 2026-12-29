#include <gtest/gtest.h>
#include "generator/GenFormat.h"
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"
#include "test_util.h"

TEST(GenFormat, WidthRangePreservesParameters) {
  EXPECT_EQ(top::gen::widthRange("8"), QString("[7:0]"));
  EXPECT_EQ(top::gen::widthRange("1"), QString());
  EXPECT_EQ(top::gen::widthRange("WIDTH"), QString("[WIDTH-1:0]"));
  EXPECT_EQ(top::gen::widthRange("datawith*2"),
            QString("[(datawith*2)-1:0]"));
  EXPECT_EQ(top::gen::widthRange("WIDTH+OFFSET"),
            QString("[(WIDTH+OFFSET)-1:0]"));
}

TEST(Generator, ScalarPortHasNoRangeAndNoParams) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r = {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
      testutil::makeRow(3, "output", "1", "y", "y", "output")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "leaf", r, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err));
  EXPECT_TRUE(code.contains("// Parameters used: (none)\n"));
  EXPECT_TRUE(testutil::hasCode(code, "  input  clk,"));
  EXPECT_TRUE(testutil::hasCode(code, "  output y"));
  EXPECT_FALSE(code.contains("wire"));
}

TEST(Generator, RejectsBadTopNameAndEmptyDesign) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r = {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "leaf", r, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  QString code, err;
  EXPECT_FALSE(top::generateTop("2bad", mods, chk.nets, chk.params, code, err));
  EXPECT_FALSE(err.isEmpty());
  const QVector<top::ModuleSource> none;
  EXPECT_FALSE(top::generateTop("top", none, chk.nets, chk.params, code, err));
  EXPECT_FALSE(err.isEmpty());
}

TEST(Generator, SameModuleTwoInstancesGetDistinctNames) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "8", "d", "din", "input")};
  QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "d", "din", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "leaf", r1, errors),
      testutil::makeModule(2, "leaf", r2, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err));
  EXPECT_TRUE(code.contains("su1_leaf"));
  EXPECT_TRUE(code.contains("su2_leaf"));
}
