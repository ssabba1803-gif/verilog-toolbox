#include <gtest/gtest.h>
#include "parser/RowValidator.h"
#include "parser/TokenRules.h"
#include "test_util.h"

TEST(AttackRules, BitDepthRejectsNonPositiveAndMalformed) {
  using top::bitDepthSyntaxOk;
  EXPECT_TRUE(bitDepthSyntaxOk("8"));
  EXPECT_TRUE(bitDepthSyntaxOk("1"));
  EXPECT_TRUE(bitDepthSyntaxOk("WIDTH+OFFSET"));
  EXPECT_TRUE(bitDepthSyntaxOk("datawith*2"));
  EXPECT_TRUE(bitDepthSyntaxOk("(WIDTH + 1) / 2"));
  EXPECT_TRUE(bitDepthSyntaxOk("$clog2(DEPTH)"));
  EXPECT_TRUE(bitDepthSyntaxOk("2*4"));
  EXPECT_TRUE(bitDepthSyntaxOk("(8)"));
  EXPECT_FALSE(bitDepthSyntaxOk(""));
  EXPECT_FALSE(bitDepthSyntaxOk("0"));
  EXPECT_FALSE(bitDepthSyntaxOk("-1"));
  EXPECT_FALSE(bitDepthSyntaxOk("2-3"));
  EXPECT_FALSE(bitDepthSyntaxOk("0+0"));
  EXPECT_FALSE(bitDepthSyntaxOk("1/0"));
  EXPECT_FALSE(bitDepthSyntaxOk("WIDTH/0"));
  EXPECT_FALSE(bitDepthSyntaxOk("WIDTH/(2-2)"));
  EXPECT_FALSE(bitDepthSyntaxOk("module"));
  EXPECT_TRUE(bitDepthSyntaxOk("WIDTH/OFFSET"));
  EXPECT_FALSE(bitDepthSyntaxOk("8.0"));
  EXPECT_FALSE(bitDepthSyntaxOk("[7:0]"));
  EXPECT_FALSE(bitDepthSyntaxOk("W I D T H"));
  EXPECT_FALSE(bitDepthSyntaxOk("8 8"));
  EXPECT_FALSE(bitDepthSyntaxOk("WIDTH; endmodule"));
  EXPECT_FALSE(bitDepthSyntaxOk("WIDTH+"));
  EXPECT_FALSE(bitDepthSyntaxOk("()"));
  EXPECT_FALSE(bitDepthSyntaxOk("(8"));
  EXPECT_FALSE(bitDepthSyntaxOk("8)"));
  EXPECT_FALSE(bitDepthSyntaxOk("$foo(8)"));
  EXPECT_FALSE(bitDepthSyntaxOk("FOO(8)"));
  EXPECT_FALSE(bitDepthSyntaxOk(QString(200, QLatin1Char('('))));
  EXPECT_FALSE(bitDepthSyntaxOk(
      QString(200, QLatin1Char('-')) + QStringLiteral("8")));
}

TEST(AttackRules, NegativeAndSpacedBitDepthRowsAreRejected) {
  QVector<top::SourceError> errors;
  top::InputRow neg = testutil::makeRow(2, "input", "-1", "a", "n", "input");
  top::validateRow(neg, "su1_m.xlsx", errors);
  EXPECT_FALSE(neg.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 2, "Bit Depth"));
  top::InputRow spaced =
      testutil::makeRow(3, "input", "W I D T H", "b", "n", "input");
  top::validateRow(spaced, "su1_m.xlsx", errors);
  EXPECT_FALSE(spaced.valid);
  top::InputRow zeroRange =
      testutil::makeRow(4, "input", "[0:0]", "c", "n", "input");
  top::validateRow(zeroRange, "su1_m.xlsx", errors);
  EXPECT_FALSE(zeroRange.valid);
  top::InputRow ok =
      testutil::makeRow(5, "input", "$clog2(DEPTH)", "d", "n", "input");
  top::validateRow(ok, "su1_m.xlsx", errors);
  EXPECT_TRUE(ok.valid);
}

TEST(AttackRules, WidthCompareIsCaseSensitiveButNormalizesZeros) {
  EXPECT_TRUE(top::sameBitDepth("8", "08"));
  EXPECT_TRUE(top::sameBitDepth(" 8 ", "8"));
  EXPECT_FALSE(top::sameBitDepth("WIDTH", "width"));
  EXPECT_FALSE(top::sameBitDepth("8", "WIDTH"));
}

TEST(AttackRules, OneBitScalarAndReservedNetNames) {
  QVector<top::SourceError> errors;
  const top::InputRow one =
      testutil::makeRow(2, "input", "1", "clk", "clk", "input");
  top::InputRow row = one;
  top::validateRow(row, "su1_m.xlsx", errors);
  EXPECT_TRUE(row.valid);
  for (const QString& kw : {QStringLiteral("reg"), QStringLiteral("wire"),
                            QStringLiteral("module"),
                            QStringLiteral("input")}) {
    top::InputRow bad =
        testutil::makeRow(3, "input", "8", "d", kw, "input");
    top::validateRow(bad, "su1_m.xlsx", errors);
    EXPECT_FALSE(bad.valid) << kw.toStdString();
  }
}
