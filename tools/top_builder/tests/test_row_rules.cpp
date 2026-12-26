#include <gtest/gtest.h>
#include "parser/RowValidator.h"
#include "test_util.h"

namespace {
top::InputRow checked(const top::InputRow& in,
                      QVector<top::SourceError>& errors) {
  top::InputRow row = in;
  top::validateRow(row, "su1_m.xlsx", errors);
  return row;
}
}  // namespace

TEST(RowRules, ValidNetRowIsNormalized) {
  QVector<top::SourceError> errors;
  const top::InputRow row = checked(
      testutil::makeRow(2, "INPUT", "8", "din", "data_in", "input"), errors);
  EXPECT_TRUE(errors.isEmpty());
  EXPECT_TRUE(row.valid);
  EXPECT_TRUE(row.isNet);
  EXPECT_EQ(row.direction, QString("input"));
  EXPECT_EQ(row.topType, QString("input"));
}

TEST(RowRules, BlankTopNetOrTopTypeIsError) {
  QVector<top::SourceError> errors;
  const top::InputRow r1 = checked(
      testutil::makeRow(2, "input", "8", "a", "", "input"), errors);
  EXPECT_FALSE(r1.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 2, "Top Net Name이 비어"));
  const top::InputRow r2 = checked(
      testutil::makeRow(3, "input", "8", "b", "net_a", ""), errors);
  EXPECT_FALSE(r2.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 3, "Top Type이 비어"));
}

TEST(RowRules, InoutAndUnknownDirectionRejected) {
  QVector<top::SourceError> errors;
  const top::InputRow r1 = checked(
      testutil::makeRow(2, "inout", "8", "a", "n", "wire"), errors);
  EXPECT_FALSE(r1.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 2, "inout"));
  const top::InputRow r2 = checked(
      testutil::makeRow(3, "bidir", "8", "b", "m", "wire"), errors);
  EXPECT_FALSE(r2.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 3, "방향 값"));
}

TEST(RowRules, NcAndConstAreAllowed) {
  QVector<top::SourceError> errors;
  const top::InputRow nc = checked(
      testutil::makeRow(2, "output", "1", "flag", "NC", ""), errors);
  EXPECT_TRUE(nc.valid);
  EXPECT_TRUE(nc.isNc);
  const top::InputRow nc2 = checked(
      testutil::makeRow(3, "output", "1", "f2", "nc", "nc"), errors);
  EXPECT_TRUE(nc2.valid);
  const top::InputRow c1 = checked(
      testutil::makeRow(4, "input", "4", "mode", "4'hF", "const"), errors);
  EXPECT_TRUE(c1.valid);
  EXPECT_TRUE(c1.isConst);
  const top::InputRow c2 = checked(
      testutil::makeRow(5, "input", "8", "d", "8'd0", ""), errors);
  EXPECT_TRUE(c2.valid);
  const top::InputRow c3 = checked(
      testutil::makeRow(6, "input", "8", "e", "8'b1010_0101", ""), errors);
  EXPECT_TRUE(c3.valid);
  EXPECT_TRUE(errors.isEmpty());
  const top::InputRow bad = checked(
      testutil::makeRow(7, "output", "1", "g", "NC", "wire"), errors);
  EXPECT_FALSE(bad.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 7, "NC/상수"));
}
