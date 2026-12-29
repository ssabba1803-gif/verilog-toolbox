#include <gtest/gtest.h>
#include <QDir>
#include <QFileInfo>
#include <QStringList>
#include <QtGlobal>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"
#include "exporter/OutputWriter.h"

namespace {

QString dumpRoot() {
  return QString::fromLocal8Bit(qgetenv("VERILOG_LINT_DUMP_DIR"));
}

bool dumpDesign(const QString& name, const apb_demux::DemuxResult& res) {
  const QString root = dumpRoot();
  if (root.isEmpty()) { return true; }
  const QString dir = root + QStringLiteral("/") + name;
  QDir().mkpath(dir);
  QStringList files;
  QString error;
  return apb_demux::writeOutputs(res, dir, files, error);
}

}  // namespace

// CI verilog-lint가 생성 RTL을 정적(iverilog/verilator) + 동적(vvp)으로
// 검증하도록 VERILOG_LINT_DUMP_DIR/apb_demux/<design>/ 에 덤프한다.
TEST(LintDump, ApbDemuxTemplate) {
  if (dumpRoot().isEmpty()) { GTEST_SKIP() << "VERILOG_LINT_DUMP_DIR 미설정"; }
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(apb_demux::templateSampleRows(), res));
  EXPECT_TRUE(dumpDesign(QStringLiteral("template"), res));
  EXPECT_TRUE(QFileInfo::exists(dumpRoot() +
      QStringLiteral("/template/global_define.vh")));
  EXPECT_TRUE(QFileInfo::exists(dumpRoot() +
      QStringLiteral("/template/apb_demux_A2B1.v")));
}

TEST(LintDump, ApbDemuxEdge) {
  if (dumpRoot().isEmpty()) { GTEST_SKIP() << "VERILOG_LINT_DUMP_DIR 미설정"; }
  const QVector<apb_demux::RawRow> rows = {
      apb_demux_test::mkRow(2, "EDGE", "AA", "0x0000", "0x0000"),
      apb_demux_test::mkRow(3, "EDGE", "AB", "0x0001", "0x00FF"),
      apb_demux_test::mkRow(4, "EDGE", "AC", "0xFFFE", "0xFFFF"),
      apb_demux_test::mkRow(5, "ONE", "SOLO", "0x1234", "0x1234")};
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res));
  EXPECT_TRUE(dumpDesign(QStringLiteral("edge"), res));
}

TEST(LintDump, ApbDemuxWide) {
  if (dumpRoot().isEmpty()) { GTEST_SKIP() << "VERILOG_LINT_DUMP_DIR 미설정"; }
  QVector<apb_demux::RawRow> rows;
  for (int i = 0; i < 12; ++i) {
    const int base = i * 0x100;
    rows << apb_demux_test::mkRow(
        i + 2, "WIDE", QString("SL%1").arg(i),
        QString("0x%1").arg(base, 4, 16, QLatin1Char('0')),
        QString("0x%1").arg(base + 0xFF, 4, 16, QLatin1Char('0')));
  }
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res));
  EXPECT_TRUE(dumpDesign(QStringLiteral("wide"), res));
}

TEST(LintDump, ApbDemuxAllMulti) {
  if (dumpRoot().isEmpty()) { GTEST_SKIP() << "VERILOG_LINT_DUMP_DIR 미설정"; }
  const QVector<apb_demux::RawRow> rows = {
      apb_demux_test::mkRow(2, "A1A", "AAA", "0x0000", "0x03FF"),
      apb_demux_test::mkRow(3, "A1B", "BBB", "0x0400", "0x07FF"),
      apb_demux_test::mkRow(4, "A1A,A1C", "CCC", "0x0800", "0x0BFF"),
      apb_demux_test::mkRow(5, "ALL", "GGG", "0x0C00", "0x0FFF"),
      apb_demux_test::mkRow(6, "A1C", "EEE", "0x1000", "0x13FF"),
      apb_demux_test::mkRow(7, "A1X,A1Y", "DDD", "0x1400", "0x17FF")};
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res))
      << res.errorText().toStdString();
  EXPECT_TRUE(dumpDesign(QStringLiteral("all_multi"), res));
  EXPECT_TRUE(QFileInfo::exists(dumpRoot() +
      QStringLiteral("/all_multi/apb_demux_top.v")));
}
