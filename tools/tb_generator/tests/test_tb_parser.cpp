#include <gtest/gtest.h>
#include <cstdio>
#include <QString>
#include <QStringList>
#include "parser/TbPortDepth.h"
#include "parser/TbVpeParser.h"
#include "parser/TbXlsxParser.h"

namespace {
QString fixture(const QString& name) {
  return QStringLiteral(TB_FIXTURE_DIR "/") + name;
}
}  // namespace

TEST(TbParser, ReadsFiveColumnPortsXlsx) {
  fprintf(stderr, "TBDBG XLS-T0\n");
  tb::TbDesign d;
  QString err;
  fprintf(stderr, "TBDBG XLS-T1\n");
  ASSERT_TRUE(tb::parseXlsxFile(fixture("sample_ports5.xlsx"), d, err))
      << err.toStdString();
  fprintf(stderr, "TBDBG T-XLS-A [%s] %d\n",
          d.moduleName.toUtf8().constData(), d.ports.size());
  EXPECT_EQ(d.moduleName, QStringLiteral("sample"));
  ASSERT_EQ(d.ports.size(), 4);
  EXPECT_EQ(d.ports.at(0).name, QStringLiteral("clk"));
  EXPECT_EQ(d.ports.at(2).name, QStringLiteral("din"));
  EXPECT_EQ(d.ports.at(2).width, 8);
  EXPECT_EQ(d.ports.at(3).direction, QStringLiteral("output"));
}

TEST(TbParser, BadXlsxRowShowsExcelErrorWithLocation) {
  tb::TbDesign d;
  QString err;
  EXPECT_FALSE(tb::parseXlsxFile(fixture("bad_ports5.xlsx"), d, err));
  EXPECT_TRUE(err.contains("[Excel 파일 수정]"));
  EXPECT_TRUE(err.contains("3행"));
  EXPECT_TRUE(err.contains("해결:"));
}

TEST(TbParser, ReadsVerilogFileThroughVpeCore) {
  fprintf(stderr, "TBDBG VPE-T0\n");
  tb::TbDesign d;
  QString err;
  fprintf(stderr, "TBDBG VPE-T1\n");
  ASSERT_TRUE(tb::parseVerilogFile(fixture("sample_dut.v"), d, err))
      << err.toStdString();
  fprintf(stderr, "TBDBG T-VPE-A [%s] %d\n",
          d.moduleName.toUtf8().constData(), d.ports.size());
  EXPECT_EQ(d.moduleName, QStringLiteral("sample_dut"));
  QStringList names;
  for (const tb::TbPort& p : d.ports) { names << p.name; }
  fprintf(stderr, "TBDBG T-VPE-B %d\n", names.size());
  EXPECT_TRUE(names.contains("clk"));
  EXPECT_TRUE(names.contains("rst_n"));
  EXPECT_TRUE(names.contains("din"));
  EXPECT_TRUE(names.contains("dout"));
}

TEST(TbParser, MultipleModulesTopIsUniqueTop) {
  tb::TbDesign d;
  QString err;
  ASSERT_TRUE(tb::parseVerilogFile(fixture("multi_module.v"), d, err))
      << err.toStdString();
  EXPECT_EQ(d.moduleName, QStringLiteral("multi_top"));
}

TEST(TbParser, MissingFileShowsEnvironmentError) {
  tb::TbDesign d;
  QString err;
  EXPECT_FALSE(tb::parseVerilogFile(fixture("nope.v"), d, err));
  EXPECT_TRUE(err.contains("[PC 환경 확인]"));
  EXPECT_TRUE(err.contains("해결:"));
}

TEST(TbDepth, ParsesRangeAndExpression) {
  int w = 0;
  bool known = true;
  QString expr;
  EXPECT_TRUE(tb::parseBitDepth("[7:0]", w, known, expr));
  EXPECT_TRUE(known);
  EXPECT_EQ(w, 8);
  EXPECT_TRUE(tb::parseBitDepth("WIDTH*2", w, known, expr));
  EXPECT_FALSE(known);
  EXPECT_EQ(expr, QStringLiteral("WIDTH*2"));
  EXPECT_FALSE(tb::parseBitDepth("", w, known, expr));
}
