#include <gtest/gtest.h>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"

namespace {

apb_demux::DemuxResult build(const QVector<apb_demux::RawRow>& rows) {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(rows, res);
  return res;
}

bool hasNote(const apb_demux::Row& row, const QString& note) {
  return row.notes.contains(note);
}

}  // namespace

TEST(DmxValidate, BaseGreaterThanEnd) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0400", "0x03FF")});
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(res.modules.isEmpty());
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(res.issues.at(0).message.contains(
      QStringLiteral("BASE(0x0400)가 END(0x03FF)보다 큽니다")));
  EXPECT_TRUE(hasNote(res.rows.at(0), QStringLiteral("BASE>END")));
}

TEST(DmxValidate, RangeOutOfBoundsAndNegative) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x10000", "0x2000"),
       apb_demux_test::mkRow(3, "A1A", "BBB", "-0x1", "0x03FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 2);
  EXPECT_TRUE(res.issues.at(0).message.contains(
      QStringLiteral("0xFFFF를 초과")));
  EXPECT_TRUE(hasNote(res.rows.at(0), QStringLiteral("BASE 오류")));
  EXPECT_TRUE(res.issues.at(1).message.contains(QStringLiteral("음수")));
}

TEST(DmxValidate, BadHexFormat) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "1234", "0x03FF"),
       apb_demux_test::mkRow(3, "A1A", "BBB", "0x0000", "0xZZ")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 2);
  EXPECT_TRUE(res.issues.at(0).message.contains(
      QStringLiteral("hex 형식")));
  EXPECT_TRUE(res.issues.at(1).message.contains(
      QStringLiteral("hex 숫자가 아닌")));
  EXPECT_TRUE(hasNote(res.rows.at(1), QStringLiteral("END 오류")));
}

TEST(DmxValidate, EmptyAndInvalidSubTop) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "", "AAA", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(3, "a-b", "BBB", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(4, "wire", "CCC", "0x0000", "0x03FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 3);
  EXPECT_TRUE(hasNote(res.rows.at(0), QStringLiteral("빈 SubTop")));
  EXPECT_TRUE(hasNote(res.rows.at(1), QStringLiteral("비식별자")));
  EXPECT_TRUE(hasNote(res.rows.at(2), QStringLiteral("예약어")));
}

TEST(DmxValidate, EmptyInvalidAndKeywordAlgorithm) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "A1A", "", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(3, "A1B", "1bad", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(4, "A1C", "module", "0x0000", "0x03FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 3);
  EXPECT_TRUE(hasNote(res.rows.at(0), QStringLiteral("빈 Algorithm")));
  EXPECT_TRUE(hasNote(res.rows.at(1), QStringLiteral("비식별자")));
  EXPECT_TRUE(hasNote(res.rows.at(2), QStringLiteral("예약어")));
}

TEST(DmxValidate, BoundaryTouchOverlaps) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(3, "A1A", "BBB", "0x0400", "0x07FF"),
       apb_demux_test::mkRow(4, "A1A", "CCC", "0x07FF", "0x07FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(hasNote(res.rows.at(2), QStringLiteral("겹침: BBB")));
}

TEST(DmxValidate, SinglePointRangeValid) {
  const auto res = build(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x1234", "0x1234")});
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  EXPECT_EQ(res.rows.at(0).base, 0x1234);
  EXPECT_EQ(res.rows.at(0).end, 0x1234);
  EXPECT_TRUE(res.rows.at(0).inRange(0x1234));
  EXPECT_FALSE(res.rows.at(0).inRange(0x1235));
}
