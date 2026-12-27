#include <gtest/gtest.h>
#include <QMap>
#include <QString>
#include "parser/TextRules.h"
#include "parser/WidthEval.h"

TEST(BypassCore, WidthEvalHandlesParamsAndOperators) {
  QMap<QString, qlonglong> vars;
  vars.insert("WIDTH", 8);
  vars.insert("OFFSET", 8);
  EXPECT_EQ(bypass::evalWidthExpr("8", {}).value, 8);
  EXPECT_EQ(bypass::evalWidthExpr("WIDTH", vars).value, 8);
  EXPECT_EQ(bypass::evalWidthExpr("WIDTH + 1", vars).value, 9);
  EXPECT_EQ(bypass::evalWidthExpr("(WIDTH+OFFSET)*2", vars).value, 32);
  EXPECT_EQ(bypass::evalWidthExpr("$clog2(16)", vars).value, 4);
  EXPECT_TRUE(bypass::evalWidthExpr("WIDTH", {}).syntaxOk);
  EXPECT_FALSE(bypass::evalWidthExpr("WIDTH", {}).constant);
  EXPECT_FALSE(bypass::evalWidthExpr("8 8", {}).syntaxOk);
  EXPECT_FALSE(bypass::evalWidthExpr("10/0", {}).syntaxOk);
  EXPECT_FALSE(bypass::evalWidthExpr("8+", {}).syntaxOk);
  EXPECT_FALSE(bypass::evalWidthExpr("", {}).syntaxOk);
}

TEST(BypassCore, BitDepthAndIdentifierRules) {
  EXPECT_TRUE(bypass::isIdentifier("din_0"));
  EXPECT_FALSE(bypass::isIdentifier("2din"));
  EXPECT_FALSE(bypass::isIdentifier("module"));
  EXPECT_FALSE(bypass::isIdentifier("a-b"));
  EXPECT_TRUE(bypass::bitDepthExprOk("8"));
  EXPECT_TRUE(bypass::bitDepthExprOk("WIDTH"));
  EXPECT_TRUE(bypass::bitDepthExprOk("WIDTH + 4"));
  EXPECT_FALSE(bypass::bitDepthExprOk("0"));
  EXPECT_FALSE(bypass::bitDepthExprOk("8-8"));
  EXPECT_FALSE(bypass::bitDepthExprOk("8:0"));
  EXPECT_FALSE(bypass::bitDepthExprOk("W I D T H"));
}
