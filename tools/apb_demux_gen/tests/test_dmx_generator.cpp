#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"
#include "exporter/OutputWriter.h"

namespace {

QVector<apb_demux::RawRow> twoSlaveRows() {
  return {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
          apb_demux_test::mkRow(3, "A1A", "BBB", "0x0400", "0x07FF")};
}

QString readText(const QString& path) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(f.readAll());
}

}  // namespace

TEST(DmxGen, ModuleVerilogFormat) {
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(twoSlaveRows(), res));
  ASSERT_EQ(res.modules.size(), 1);
  const QString& v = res.modules.at(0).verilog;
  EXPECT_TRUE(v.contains(QStringLiteral("`include \"global_define.vh\"")));
  EXPECT_TRUE(v.contains(QStringLiteral("module apb_demux_A1A (")));
  EXPECT_TRUE(v.contains(QStringLiteral("input             M_PSEL,")));
  EXPECT_TRUE(v.contains(QStringLiteral("input      [15:0] M_PADDR,")));
  EXPECT_TRUE(v.contains(QStringLiteral("output reg        M_PREADY,")));
  EXPECT_TRUE(v.contains(QStringLiteral("output reg [31:0] M_PRDATA,")));
  EXPECT_TRUE(v.contains(QStringLiteral("output reg        M_PSLVERR,")));
  EXPECT_TRUE(v.contains(QStringLiteral("output            PSEL_AAA,")));
  EXPECT_TRUE(v.contains(QStringLiteral("input             PREADY_AAA,")));
  EXPECT_TRUE(v.contains(QStringLiteral("input      [31:0] PRDATA_AAA,")));
  EXPECT_TRUE(v.contains(QStringLiteral("input             PSLVERR_AAA,")));
  EXPECT_TRUE(v.contains(QStringLiteral("input             PSLVERR_BBB\n);")));
  EXPECT_TRUE(v.contains(QStringLiteral(
      "assign PSEL_AAA = M_PSEL && (M_PADDR >= `APB_AAA_BASE) && "
      "(M_PADDR <= `APB_AAA_END);")));
  EXPECT_TRUE(v.contains(QStringLiteral(
      "assign PSEL_BBB = M_PSEL && (M_PADDR >= `APB_BBB_BASE) && "
      "(M_PADDR <= `APB_BBB_END);")));
  EXPECT_TRUE(v.contains(QStringLiteral("always @(*) begin")));
  EXPECT_TRUE(v.contains(QStringLiteral("if (PSEL_AAA) begin")));
  EXPECT_TRUE(v.contains(QStringLiteral("end else if (PSEL_BBB) begin")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PREADY  = PREADY_AAA;")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PRDATA  = PRDATA_BBB;")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PSLVERR = PSLVERR_AAA;")));
  EXPECT_TRUE(v.contains(QStringLiteral("end else begin")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PREADY  = 1'b1;")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PRDATA  = 32'h0;")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PSLVERR = 1'b0;")));
  EXPECT_TRUE(v.contains(QStringLiteral("endmodule")));
}

TEST(DmxGen, GlobalDefineFormatAllRows) {
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(twoSlaveRows(), res));
  const QString& g = res.globalDefine;
  EXPECT_TRUE(g.contains(QStringLiteral("`define APB_AAA_BASE 16'h0000")));
  EXPECT_TRUE(g.contains(QStringLiteral("`define APB_AAA_END  16'h03FF")));
  EXPECT_TRUE(g.contains(QStringLiteral("`define APB_BBB_BASE 16'h0400")));
  EXPECT_TRUE(g.contains(QStringLiteral("`define APB_BBB_END  16'h07FF")));
  EXPECT_TRUE(g.contains(QStringLiteral("SubTops: 1, Slaves: 2")));
}

TEST(DmxGen, MultiSubTopSplitOneFileEach) {
  QVector<apb_demux::RawRow> rows;
  rows << apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF")
       << apb_demux_test::mkRow(3, "A1B", "BBB", "0x0400", "0x07FF")
       << apb_demux_test::mkRow(4, "A1A", "CCC", "0x0800", "0x0BFF")
       << apb_demux_test::mkRow(5, "A2B1", "DDD", "0x1000", "0x13FF");
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res));
  ASSERT_EQ(res.modules.size(), 3);
  EXPECT_EQ(res.modules.at(0).fileName, QStringLiteral("apb_demux_A1A.v"));
  EXPECT_EQ(res.modules.at(1).fileName, QStringLiteral("apb_demux_A1B.v"));
  EXPECT_EQ(res.modules.at(2).fileName, QStringLiteral("apb_demux_A2B1.v"));
  EXPECT_EQ(res.modules.at(0).rowIndexes.size(), 2);
  EXPECT_TRUE(res.modules.at(0).verilog.contains(
      QStringLiteral("PSEL_CCC")));
  EXPECT_FALSE(res.modules.at(0).verilog.contains(
      QStringLiteral("PSEL_BBB")));
  EXPECT_TRUE(res.modules.at(1).verilog.contains(
      QStringLiteral("PSEL_BBB")));
  EXPECT_EQ(res.globalDefine.count(QStringLiteral("_BASE 16'h")), 4);
  EXPECT_EQ(res.globalDefine.count(QStringLiteral("_END  16'h")), 4);
}

TEST(DmxGen, SingleSlaveHasNoElseIf) {
  const QVector<apb_demux::RawRow> rows = {
      apb_demux_test::mkRow(2, "ONE", "SOLO", "0x1234", "0x1234")};
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res));
  const QString& v = res.modules.at(0).verilog;
  EXPECT_TRUE(v.contains(QStringLiteral("if (PSEL_SOLO) begin")));
  EXPECT_FALSE(v.contains(QStringLiteral("else if")));
  EXPECT_TRUE(v.contains(QStringLiteral("end else begin")));
}

TEST(DmxGen, WriteOutputsCreatesAllFiles) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(twoSlaveRows(), res));
  QStringList files;
  QString error;
  ASSERT_TRUE(apb_demux::writeOutputs(res, dir.path(), files, error))
      << error.toStdString();
  EXPECT_EQ(files, (QStringList{"global_define.vh", "apb_demux_A1A.v"}));
  EXPECT_EQ(readText(dir.filePath(QStringLiteral("global_define.vh"))),
            res.globalDefine);
  EXPECT_EQ(readText(dir.filePath(QStringLiteral("apb_demux_A1A.v"))),
            res.modules.at(0).verilog);
}

TEST(DmxGen, WriteOutputsBlockedWhenInvalid) {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(
      {apb_demux_test::mkRow(2, "A1A", "AAA", "0x0400", "0x03FF")}, res);
  QStringList files;
  QString error;
  EXPECT_FALSE(apb_demux::writeOutputs(res, QDir::tempPath(), files, error));
  EXPECT_TRUE(error.contains(QStringLiteral("생성할 코드가 없습니다")));
  EXPECT_TRUE(files.isEmpty());
}
