#include <gtest/gtest.h>
#include "parser/RowValidator.h"
#include "inst_util.h"
#include "test_util.h"

namespace {
top::InputRow checked(const top::InputRow& in,
                      QVector<top::SourceError>& errors) {
  top::InputRow row = in;
  top::validateRow(row, "su1_m.xlsx", errors);
  return row;
}
}  // namespace

TEST(SliceSyntax, ValidTemplatesAreParsed) {
  QVector<top::SourceError> errors;
  const top::InputRow a = checked(
      testutil::makeRow(2, "input", "8", "d", "bus[7:0]", "wire"), errors);
  EXPECT_TRUE(a.valid);
  EXPECT_EQ(a.netBase, QString("bus"));
  EXPECT_TRUE(a.sliced);
  EXPECT_EQ(a.sliceHi, 7);
  EXPECT_EQ(a.sliceLo, 0);
  const top::InputRow b = checked(
      testutil::makeRow(3, "input", "1", "f", "flags[0]", "wire"), errors);
  EXPECT_TRUE(b.valid);
  EXPECT_EQ(b.sliceHi, 0);
  EXPECT_EQ(b.sliceLo, 0);
  const top::InputRow c = checked(testutil::makeRow(
      4, "input", "4", "d", "data_{i}[3:0]", "wire"), errors);
  EXPECT_TRUE(c.valid);
  EXPECT_EQ(c.netBase, QString("data_{i}"));
  EXPECT_TRUE(c.hasIndexPlaceholder);
  EXPECT_TRUE(c.sliced);
  EXPECT_EQ(c.sliceHi, 3);
  const top::InputRow d = checked(
      testutil::makeRow(5, "input", "8", "d", "data_{i}", "input"), errors);
  EXPECT_TRUE(d.valid);
  EXPECT_EQ(d.netBase, QString("data_{i}"));
  EXPECT_TRUE(d.hasIndexPlaceholder);
  EXPECT_FALSE(d.sliced);
  EXPECT_TRUE(errors.isEmpty());
}

TEST(SliceSyntax, InvalidSlicesAreExcelErrors) {
  const QStringList bad = {
      "bus[0:7]", "bus[-1:0]", "bus[7:]", "bus[:0]", "bus[3.5]",
      "bus[7:0]x", "bus[]", "bus[a:b]", "bus[1:0:0]", "data_{x}", "{i}",
      "bus[65536:0]", "bus [7:0]"};
  for (const QString& net : bad) {
    QVector<top::SourceError> errors;
    const top::InputRow row = checked(
        testutil::makeRow(2, "input", "8", "d", net, "wire"), errors);
    EXPECT_FALSE(row.valid) << net.toStdString();
    EXPECT_FALSE(errors.isEmpty()) << net.toStdString();
    EXPECT_EQ(errors.first().column, QString("D")) << net.toStdString();
    EXPECT_EQ(errors.first().target,
              toolbox::ErrorTarget::ExcelFile) << net.toStdString();
    EXPECT_TRUE(errors.first().toText().contains("[Excel 파일 수정]"))
        << net.toStdString();
  }
}

TEST(SliceSyntax, ReversedAndTooLargeGiveSpecificCauses) {
  QVector<top::SourceError> errors;
  checked(testutil::makeRow(2, "input", "8", "d", "bus[0:7]", "wire"),
          errors);
  EXPECT_TRUE(instutil::hasExcelError(errors, "역순"));
  QVector<top::SourceError> errors2;
  checked(testutil::makeRow(2, "input", "8", "d", "bus[65536:0]", "wire"),
          errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "너무 큽니다"));
  QVector<top::SourceError> errors3;
  checked(testutil::makeRow(2, "input", "8", "d", "data_{x}", "wire"),
          errors3);
  EXPECT_TRUE(instutil::hasExcelError(errors3, "플레이스홀더"));
}
