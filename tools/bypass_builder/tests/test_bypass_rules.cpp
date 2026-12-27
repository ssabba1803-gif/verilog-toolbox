#include <gtest/gtest.h>
#include "bypass_test_util.h"
#include "validator/RuleResolver.h"

using bypasstest::hasError;

TEST(BypassCore, RuleResolverCoversAllRuleKinds) {
  const bypass::Design d = bypasstest::sampleDesign();
  QVector<bypass::Rule> rules;
  QVector<bypass::SourceError> errors;
  ASSERT_TRUE(bypass::resolveRules(d, rules, errors))
      << (errors.isEmpty() ? "" : errors.first().toText().toStdString());
  ASSERT_EQ(rules.size(), 4);
  EXPECT_EQ(rules.at(0).kind, bypass::Rule::Direct);
  EXPECT_EQ(rules.at(0).assignText, QString("assign y = a;"));
  EXPECT_EQ(rules.at(1).kind, bypass::Rule::PreadyOne);
  EXPECT_EQ(rules.at(1).assignText, QString("assign pready = 1'b1;"));
  EXPECT_EQ(rules.at(2).kind, bypass::Rule::Zero);
  EXPECT_EQ(rules.at(2).assignText, QString("assign z = {4{1'b0}};"));
  EXPECT_EQ(rules.at(3).kind, bypass::Rule::Constant);
  EXPECT_EQ(rules.at(3).assignText, QString("assign v = 8'hA5;"));
}

TEST(BypassCore, RuleErrorsAreExcelFileThreePart) {
  bypass::Design d = bypasstest::sampleDesign();
  d.ports[3].bypassSpec = "b";
  QVector<bypass::Rule> rules;
  QVector<bypass::SourceError> errors;
  EXPECT_FALSE(bypass::resolveRules(d, rules, errors));
  EXPECT_TRUE(hasError(errors, "폭 불일치"));
  EXPECT_TRUE(errors.first().toText().contains("[Excel 파일 수정]"));
  EXPECT_TRUE(errors.first().toText().contains("원인:"));
  EXPECT_TRUE(errors.first().toText().contains("해결:"));
  bypass::Design d2 = bypasstest::sampleDesign();
  d2.ports[3].bypassSpec = "nope";
  errors.clear();
  EXPECT_FALSE(bypass::resolveRules(d2, rules, errors));
  EXPECT_TRUE(hasError(errors, "찾을 수 없습니다"));
  bypass::Design d3 = bypasstest::sampleDesign();
  d3.ports[3].bypassSpec = "v";
  errors.clear();
  EXPECT_FALSE(bypass::resolveRules(d3, rules, errors));
  EXPECT_TRUE(hasError(errors, "output 포트"));
  bypass::Design d4 = bypasstest::sampleDesign();
  d4.ports[0].bypassSpec = "1";
  errors.clear();
  EXPECT_FALSE(bypass::resolveRules(d4, rules, errors));
  EXPECT_TRUE(hasError(errors, "input 포트"));
  bypass::Design d5 = bypasstest::sampleDesign();
  d5.ports[5].bypassSpec = "0x1FF";
  errors.clear();
  EXPECT_FALSE(bypass::resolveRules(d5, rules, errors));
  EXPECT_TRUE(hasError(errors, "폭 4비트를 넘습니다"));
  bypass::Design d6 = bypasstest::sampleDesign();
  d6.ports[6].bypassSpec = "8'hZZ";
  errors.clear();
  EXPECT_FALSE(bypass::resolveRules(d6, rules, errors));
  EXPECT_TRUE(hasError(errors, "형식이 올바르지 않습니다"));
}
