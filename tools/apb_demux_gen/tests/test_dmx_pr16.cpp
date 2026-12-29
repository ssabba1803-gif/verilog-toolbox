#include <gtest/gtest.h>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"
#include "sim/StaticCheck.h"

namespace {

using apb_demux_test::mkRow;

QVector<apb_demux::RawRow> allMultiRows() {
  return {
      mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
      mkRow(3, "A1B", "BBB", "0x0400", "0x07FF"),
      mkRow(4, " A1A , A1C ", "CCC", "0x0800", "0x0BFF"),
      mkRow(5, "ALL", "GGG", "0x0C00", "0x0FFF"),
      mkRow(6, "A1C", "EEE", "0x1000", "0x13FF"),
      mkRow(7, "A1X,A1Y", "DDD", "0x1400", "0x17FF")};
}

apb_demux::DemuxResult build(const QVector<apb_demux::RawRow>& rows) {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(rows, res);
  return res;
}

}  // namespace

TEST(DmxPr16, AllAndCommaExpandPerSubTop) {
  const auto res = build(allMultiRows());
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  EXPECT_EQ(res.subTops, (QStringList{"A1A", "A1B", "A1C", "A1X", "A1Y"}));
  EXPECT_EQ(res.modules.size(), 5);
  EXPECT_EQ(res.slaveCount("A1A"), 3);
  EXPECT_EQ(res.slaveCount("A1B"), 2);
  EXPECT_EQ(res.slaveCount("A1C"), 3);
  EXPECT_EQ(res.slaveCount("A1X"), 2);
  const QString& a1a = res.modules.at(0).verilog;
  EXPECT_TRUE(a1a.contains("PSEL_AAA"));
  EXPECT_TRUE(a1a.contains("PSEL_CCC"));
  EXPECT_TRUE(a1a.contains("PSEL_GGG"));
  EXPECT_FALSE(a1a.contains("PSEL_BBB"));
  EXPECT_TRUE(res.modules.at(3).verilog.contains("PSEL_DDD"));
}

TEST(DmxPr16, GlobalDefineDefinedOnceAcrossExpansion) {
  const auto res = build(allMultiRows());
  ASSERT_TRUE(res.ok);
  EXPECT_EQ(res.globalDefine.count("_BASE 16'h"), 6);
  EXPECT_EQ(res.globalDefine.count("_END  16'h"), 6);
  EXPECT_EQ(res.globalDefine.count("`define APB_GGG_BASE"), 1);
  EXPECT_EQ(res.globalDefine.count("`define APB_CCC_BASE"), 1);
  EXPECT_EQ(res.globalDefine.count("`define APB_DDD_BASE"), 1);
}

TEST(DmxPr16, TopVerilogPureAssignUniqueOnly) {
  const auto res = build(allMultiRows());
  ASSERT_TRUE(res.ok);
  const QString& t = res.topVerilog;
  EXPECT_TRUE(t.contains("module apb_demux_top ("));
  EXPECT_TRUE(t.contains("assign PSEL_A1A = PSEL_M && ((PADDR_M >= "
                         "`APB_AAA_BASE && PADDR_M <= `APB_AAA_END));"));
  EXPECT_TRUE(t.contains("assign PSEL_A1B = PSEL_M && ((PADDR_M >= "
                         "`APB_BBB_BASE && PADDR_M <= `APB_BBB_END));"));
  EXPECT_TRUE(t.contains("PSEL_A1X ? PREADY_A1X"));
  EXPECT_TRUE(t.contains("PSEL_A1Y ? PSLVERR_A1Y"));
  EXPECT_TRUE(t.contains(" : 1'b1;"));
  EXPECT_TRUE(t.contains(" : 32'h0;"));
  EXPECT_TRUE(t.contains(" : 1'b0;"));
  EXPECT_FALSE(t.contains("APB_GGG_BASE"));
  EXPECT_FALSE(t.contains("APB_CCC_BASE"));
  EXPECT_FALSE(t.contains("APB_DDD_BASE"));
  EXPECT_FALSE(t.contains("always"));
  EXPECT_FALSE(t.contains("output reg"));
  EXPECT_TRUE(apb_demux::staticConsistencyProblems(res).isEmpty());
}

TEST(DmxPr16, ZeroUniqueSubTopWarnsAndAlwaysZero) {
  const auto res = build(allMultiRows());
  ASSERT_TRUE(res.ok);
  EXPECT_EQ(res.errorCount(), 0);
  EXPECT_EQ(res.warningCount(), 2);
  QString joined;
  for (const auto& it : res.issues) { joined += it.message + "\n"; }
  EXPECT_TRUE(joined.contains("A1X"));
  EXPECT_TRUE(joined.contains("A1Y"));
  EXPECT_TRUE(res.topVerilog.contains(
      "assign PSEL_A1X = PSEL_M && ((PADDR_M >= 16'hFFFF)"));
}

TEST(DmxPr16, AllOnlyWithoutIndividualSubTopBlocked) {
  const auto res = build(
      {mkRow(2, "ALL", "AAA", "0x0000", "0x03FF"),
       mkRow(3, "*", "BBB", "0x0400", "0x07FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(res.issues.at(0).message.contains("개별 SubTop"));
  EXPECT_TRUE(res.rows.at(0).notes.contains("개별 SubTop 없음"));
  EXPECT_TRUE(res.modules.isEmpty());
  EXPECT_TRUE(res.topVerilog.isEmpty());
}

TEST(DmxPr16, AllOverlapNamesExpandedSubTop) {
  const auto res = build(
      {mkRow(2, "A1B", "EEE", "0x1400", "0x17FF"),
       mkRow(3, "ALL", "FFF", "0x1500", "0x15FF"),
       mkRow(4, "A1A", "GGG", "0x2000", "0x23FF")});
  EXPECT_FALSE(res.ok);
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_EQ(res.issues.at(0).message,
      QStringLiteral("A1B · FFF (0x1500~0x15FF) — "
                     "A1B · EEE (0x1400~0x17FF)와 주소 범위가 겹칩니다 "
                     "(생성 차단)"));
  EXPECT_TRUE(res.rows.at(1).notes.contains("겹침: EEE"));
}

TEST(DmxPr16, TrimDedupeAndCaseCollisionTokens) {
  const auto okRes = build(
      {mkRow(2, " A1A , A1A ,A1B ", "AAA", "0x0000", "0x03FF")});
  ASSERT_TRUE(okRes.ok) << okRes.errorText().toStdString();
  EXPECT_EQ(okRes.subTops, (QStringList{"A1A", "A1B"}));
  EXPECT_EQ(okRes.warningCount(), 2);
  const auto badRes = build(
      {mkRow(2, "A1A,A1B", "AAA", "0x0000", "0x03FF"),
       mkRow(3, "a1b", "BBB", "0x0400", "0x07FF")});
  EXPECT_FALSE(badRes.ok);
  EXPECT_TRUE(badRes.rows.at(1).notes.contains("대소문자 중복"));
}
