#include <gtest/gtest.h>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"

namespace {

apb_demux::DemuxResult build2(const QVector<apb_demux::RawRow>& rows) {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(rows, res);
  return res;
}

}  // namespace

TEST(DmxValidate2, DuplicateAlgorithmCaseInsensitive) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(3, "A1B", "aaa", "0x0000", "0x03FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(res.issues.at(0).message.contains(QStringLiteral("중복")));
  EXPECT_TRUE(res.issues.at(0).message.contains(QStringLiteral("2행")));
  EXPECT_TRUE(res.rows.at(1).notes.contains(QStringLiteral("중복")));
  EXPECT_FALSE(res.rows.at(0).hasError());
}

TEST(DmxValidate2, SubTopCaseCollision) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
       apb_demux_test::mkRow(3, "a1a", "BBB", "0x0000", "0x03FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(res.rows.at(1).notes.contains(
      QStringLiteral("대소문자 중복")));
}

TEST(DmxValidate2, OverlapWithinSameSubTopBlocked) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1B", "EEE", "0x1400", "0x17FF"),
       apb_demux_test::mkRow(3, "A1B", "FFF", "0x1700", "0x1BFF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_EQ(res.issues.at(0).message,
      QStringLiteral("A1B · FFF (0x1700~0x1BFF) — "
                     "A1B · EEE (0x1400~0x17FF)와 주소 범위가 겹칩니다 "
                     "(생성 차단)"));
  EXPECT_TRUE(res.rows.at(1).notes.contains(QStringLiteral("겹침: EEE")));
  EXPECT_FALSE(res.rows.at(0).hasError());
  EXPECT_TRUE(res.modules.isEmpty());
}

TEST(DmxValidate2, OverlapAcrossDifferentSubTopAllowed) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1B", "EEE", "0x1400", "0x17FF"),
       apb_demux_test::mkRow(3, "A1C", "FFF", "0x1700", "0x1BFF")});
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  EXPECT_EQ(res.modules.size(), 2);
}

TEST(DmxValidate2, OverlapChainMultipleNotes) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x0FFF"),
       apb_demux_test::mkRow(3, "A1A", "BBB", "0x0100", "0x0200"),
       apb_demux_test::mkRow(4, "A1A", "CCC", "0x0800", "0x0900")});
  EXPECT_FALSE(res.ok);
  EXPECT_EQ(res.issues.size(), 2);
  EXPECT_TRUE(res.rows.at(1).notes.contains(QStringLiteral("겹침: AAA")));
  EXPECT_TRUE(res.rows.at(2).notes.contains(QStringLiteral("겹침: AAA")));
}

TEST(DmxValidate2, NoRowsBlocked) {
  const auto res = build2({});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(res.issues.at(0).message.contains(
      QStringLiteral("데이터 행이 없습니다")));
}

TEST(DmxValidate2, ErrorCountMatchesIssues) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0400", "0x03FF"),
       apb_demux_test::mkRow(3, "A1A", "1bad", "0x0000", "0x03FF")});
  EXPECT_EQ(res.errorCount(), static_cast<int>(res.issues.size()));
  EXPECT_EQ(res.errorCount(), 2);
}

TEST(DmxValidate2, OverlapPairsCappedAndFast) {
  QVector<apb_demux::RawRow> rows;
  for (int i = 0; i < 120; ++i) {
    rows << apb_demux_test::mkRow(
        i + 2, "A1A", QString("ALG%1").arg(i), "0x0000", "0x00FF");
  }
  const auto res = build2(rows);
  EXPECT_FALSE(res.ok);
  EXPECT_LE(res.issues.size(), 1001);
  bool capped = false;
  for (const auto& is : res.issues) {
    if (is.message.contains(QStringLiteral("넘어"))) { capped = true; }
  }
  EXPECT_TRUE(capped);
}

TEST(DmxValidate2, ReservedSubTopTopAndMBlocked) {
  const auto rTop = build2(
      {apb_demux_test::mkRow(2, "top", "AAA", "0x0000", "0x000F")});
  EXPECT_FALSE(rTop.ok);
  const auto rM = build2(
      {apb_demux_test::mkRow(2, "m", "AAA", "0x0000", "0x000F")});
  EXPECT_FALSE(rM.ok);
}

TEST(DmxValidate2, ReservedAlgorithmMBlocked) {
  const auto res = build2(
      {apb_demux_test::mkRow(2, "A1A", "m", "0x0000", "0x000F")});
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(res.errorText().contains(QStringLiteral("M")));
}
