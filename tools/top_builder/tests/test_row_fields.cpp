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

TEST(RowFields, BitDepthAndNamesAreValidated) {
  QVector<top::SourceError> errors;
  const top::InputRow r1 = checked(
      testutil::makeRow(2, "input", "", "a", "n", "input"), errors);
  EXPECT_FALSE(r1.valid);
  const top::InputRow r2 = checked(
      testutil::makeRow(3, "input", "0", "b", "n", "input"), errors);
  EXPECT_FALSE(r2.valid);
  const top::InputRow r3 = checked(
      testutil::makeRow(4, "input", "WIDTH; endmodule", "c", "n", "input"),
      errors);
  EXPECT_FALSE(r3.valid);
  const top::InputRow r4 = checked(
      testutil::makeRow(5, "input", "WIDTH+OFFSET", "1bad", "n", "input"),
      errors);
  EXPECT_FALSE(r4.valid);
  const top::InputRow r5 = checked(
      testutil::makeRow(6, "input", "datawith*2", "reg", "n", "input"),
      errors);
  EXPECT_FALSE(r5.valid);
  const top::InputRow r6 = checked(
      testutil::makeRow(7, "input", "8", "d", "wire", "input"), errors);
  EXPECT_FALSE(r6.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 2, "Bit Depth가 비어"));
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 3, "Bit Depth"));
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 4, "Bit Depth"));
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 5, "Signal Name"));
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 6, "Signal Name"));
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 7, "Top Net Name"));
}

TEST(RowFields, ValidSymbolicWidthsPass) {
  QVector<top::SourceError> errors;
  top::InputRow ok1 = checked(
      testutil::makeRow(2, "input", "WIDTH+OFFSET", "a", "n", "input"),
      errors);
  top::InputRow ok2 = checked(
      testutil::makeRow(3, "input", "datawith*2", "b", "n", "input"),
      errors);
  EXPECT_TRUE(ok1.valid);
  EXPECT_TRUE(ok2.valid);
  EXPECT_TRUE(errors.isEmpty());
}
