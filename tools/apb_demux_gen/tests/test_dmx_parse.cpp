#include <gtest/gtest.h>
#include <QDir>
#include <QFileInfo>
#include <QTemporaryDir>
#include "api/DemuxBuilder.h"
#include "dmx_test_util.h"
#include "parser/Hex16.h"
#include "parser/Ident.h"

TEST(DmxParse, Hex16ValidAndInvalid) {
  quint16 v = 0;
  QString cause;
  EXPECT_TRUE(apb_demux::parseHex16(QStringLiteral("0x0000"), v, cause));
  EXPECT_EQ(v, 0);
  EXPECT_TRUE(apb_demux::parseHex16(QStringLiteral(" 0xFFFF "), v, cause));
  EXPECT_EQ(v, 0xFFFF);
  EXPECT_TRUE(apb_demux::parseHex16(QStringLiteral("0X03ff"), v, cause));
  EXPECT_EQ(v, 0x03FF);
  EXPECT_TRUE(apb_demux::parseHex16(QStringLiteral("0x0"), v, cause));
  EXPECT_EQ(v, 0);
  EXPECT_FALSE(apb_demux::parseHex16(QStringLiteral(""), v, cause));
  EXPECT_FALSE(apb_demux::parseHex16(QStringLiteral("-0x1"), v, cause));
  EXPECT_TRUE(cause.contains(QStringLiteral("음수")));
  EXPECT_FALSE(apb_demux::parseHex16(QStringLiteral("0x10000"), v, cause));
  EXPECT_TRUE(cause.contains(QStringLiteral("0xFFFF")));
  EXPECT_FALSE(apb_demux::parseHex16(QStringLiteral("1234"), v, cause));
  EXPECT_TRUE(cause.contains(QStringLiteral("hex 형식")));
  EXPECT_FALSE(apb_demux::parseHex16(QStringLiteral("0x1G"), v, cause));
  EXPECT_FALSE(apb_demux::parseHex16(QStringLiteral("0x"), v, cause));
}

TEST(DmxParse, IdentifiersAndKeywords) {
  EXPECT_TRUE(apb_demux::isSimpleIdentifier(QStringLiteral("A1A")));
  EXPECT_TRUE(apb_demux::isSimpleIdentifier(QStringLiteral("_x9")));
  EXPECT_FALSE(apb_demux::isSimpleIdentifier(QStringLiteral("1A")));
  EXPECT_FALSE(apb_demux::isSimpleIdentifier(QStringLiteral("A-1")));
  EXPECT_FALSE(apb_demux::isSimpleIdentifier(QString()));
  EXPECT_TRUE(apb_demux::isReservedWord(QStringLiteral("module")));
  EXPECT_TRUE(apb_demux::isReservedWord(QStringLiteral("input")));
  EXPECT_FALSE(apb_demux::isReservedWord(QStringLiteral("A1A")));
}

TEST(DmxParse, TemplateRoundTrip) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath(QStringLiteral("tpl.xlsx"));
  QString error;
  ASSERT_TRUE(apb_demux::writeTemplate(path, error)) << error.toStdString();
  ASSERT_TRUE(QFileInfo::exists(path));
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromExcel(path, res))
      << res.errorText().toStdString();
  EXPECT_EQ(res.rows.size(), 12);
  EXPECT_EQ(res.subTops, (QStringList{"A1A", "A1B", "A1C", "A1D", "A2A",
                                      "A2B1", "A2B2"}));
  EXPECT_EQ(res.modules.size(), 7);
  EXPECT_EQ(res.slaveCount(QStringLiteral("A1A")), 3);
  EXPECT_TRUE(res.globalDefine.contains(
      QStringLiteral("`define APB_AAA_BASE 16'h0000\n")));
  EXPECT_TRUE(res.globalDefine.contains(
      QStringLiteral("`define APB_AAA_END  16'h03FF\n")));
  EXPECT_TRUE(res.modules.at(0).verilog.contains(
      QStringLiteral("module apb_demux_A1A (")));
  EXPECT_EQ(res.modules.at(0).fileName, QStringLiteral("apb_demux_A1A.v"));
}

TEST(DmxParse, MissingHeaderSheetIsFileError) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath(QStringLiteral("bad.xlsx"));
  ASSERT_TRUE(apb_demux_test::makeXlsx(path,
      {"Name", "Size"}, {{"A", "1"}}));
  apb_demux::DemuxResult res;
  EXPECT_FALSE(apb_demux::buildFromExcel(path, res));
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_EQ(res.issues.at(0).row, 0);
  EXPECT_TRUE(res.issues.at(0).message.contains(QStringLiteral("헤더")));
  EXPECT_TRUE(res.issues.at(0).toText().contains(
      QStringLiteral("[Excel 파일 수정]")));
}

TEST(DmxParse, UpperCaseDefineKeepsPortCase) {
  QVector<apb_demux::RawRow> rows;
  rows << apb_demux_test::mkRow(2, "A1A", "spi", "0x0000", "0x00FF");
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res));
  EXPECT_TRUE(res.globalDefine.contains(
      QStringLiteral("`define APB_SPI_BASE 16'h0000")));
  EXPECT_TRUE(res.globalDefine.contains(
      QStringLiteral("`define APB_SPI_END  16'h00FF\n")));
  const QString& v = res.modules.at(0).verilog;
  EXPECT_TRUE(v.contains(QStringLiteral("assign PSEL_spi = M_PSEL && "
                                        "(M_PADDR >= `APB_SPI_BASE)")));
  EXPECT_TRUE(v.contains(QStringLiteral("M_PREADY  = PREADY_spi;")));
}

TEST(DmxParse, MissingFileIsEnvironmentError) {
  apb_demux::DemuxResult res;
  EXPECT_FALSE(apb_demux::buildFromExcel(
      QStringLiteral("/no/such/file_xyz.xlsx"), res));
  ASSERT_EQ(res.issues.size(), 1);
  EXPECT_TRUE(res.issues.at(0).toText().contains(
      QStringLiteral("[PC 환경 확인]")));
}
