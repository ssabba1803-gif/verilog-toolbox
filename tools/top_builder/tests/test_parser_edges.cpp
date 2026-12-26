#include <gtest/gtest.h>
#include <QString>
#include "parser/TokenRules.h"
#include "test_util.h"
#include "validator/NetValidator.h"

TEST(ParserEdges, ConstantClog2IsEvaluated) {
  using top::bitDepthSyntaxOk;
  EXPECT_TRUE(bitDepthSyntaxOk("$clog2(16)"));
  EXPECT_TRUE(bitDepthSyntaxOk("$clog2(16)+1"));
  EXPECT_TRUE(bitDepthSyntaxOk("$clog2(DEPTH)"));
  EXPECT_FALSE(bitDepthSyntaxOk("$clog2(1)"));
  EXPECT_FALSE(bitDepthSyntaxOk("$clog2(0)"));
  EXPECT_FALSE(bitDepthSyntaxOk("$clog2(16)-20"));
}

TEST(ParserEdges, DollarInIdentifierIsKeptInParameterList) {
  EXPECT_EQ(top::identifiersIn("WIDTH$1+2"), QStringList{"WIDTH$1"});
  EXPECT_EQ(top::identifiersIn("$clog2(W$1)*2"), QStringList{"W$1"});
}

TEST(ParserEdges, NetNameEqualToWidthParameterIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "input", "WIDTH", "d", "WIDTH", "input")};
  top::validateNets({testutil::makeModule(1, "m1", a, errors)}, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "파라미터 이름"));
}
