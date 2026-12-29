#include <gtest/gtest.h>
#include <QFileInfo>
#include <QTemporaryDir>
#include "SimTools.h"
#include "api/DemuxBuilder.h"
#include "diagram/DemuxDiagram.h"
#include "dmx_test_util.h"
#include "sim/VerifyRunner.h"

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

apb_demux::DemuxResult buildAllMulti() {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(allMultiRows(), res);
  return res;
}

}  // namespace

TEST(DmxPr16Diagram, TopModuleAndCommonRowSelection) {
  const auto res = buildAllMulti();
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  const auto top =
      apb_demux::buildDiagramModel(res, apb_demux::topDiagramKey(), -1);
  EXPECT_TRUE(top.topModule);
  EXPECT_FALSE(top.overview);
  EXPECT_EQ(top.moduleName, QStringLiteral("apb_demux_top"));
  ASSERT_EQ(top.slaves.size(), 5);
  EXPECT_EQ(top.slaves.at(0).algorithm, QStringLiteral("A1A"));
  EXPECT_EQ(top.slaves.at(0).pselPort, QStringLiteral("PSEL_A1A"));
  EXPECT_EQ(top.slaves.at(0).rangeText, QStringLiteral("고유 1개"));
  EXPECT_EQ(top.slaves.at(3).rangeText, QStringLiteral("고유 0개"));
  const QString svg = apb_demux::buildDiagramSvg(top);
  EXPECT_TRUE(svg.contains(QStringLiteral("apb_demux_top")));
  EXPECT_TRUE(svg.contains(QStringLiteral("PSEL_A1A")));
  EXPECT_TRUE(svg.contains(QStringLiteral("PSEL_A1X")));
  const auto m = apb_demux::buildDiagramModel(res, "A1B", 3);
  EXPECT_EQ(m.selectedIndex, 1);
  const auto topSel =
      apb_demux::buildDiagramModel(res, apb_demux::topDiagramKey(), 3);
  EXPECT_EQ(topSel.selectedIndex, -1);
  const auto topSel2 =
      apb_demux::buildDiagramModel(res, apb_demux::topDiagramKey(), 0);
  EXPECT_EQ(topSel2.selectedIndex, 0);
}

TEST(DmxPr16Verify, FullVerifyAllMultiDesign) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  auto res = buildAllMulti();
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  const apb_demux::VerifyReport rep =
      apb_demux::runFullVerify(res, dir.path());
  EXPECT_TRUE(rep.ok) << rep.log.toStdString();
  EXPECT_TRUE(QFileInfo::exists(
      dir.filePath(QStringLiteral("apb_demux_top.v"))));
  EXPECT_TRUE(QFileInfo::exists(
      dir.filePath(QStringLiteral("apb_demux_A1X.v"))));
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (tools.ok && tools.hasVerilator) {
    EXPECT_EQ(rep.staticPass, 1 + 6 * 2);
    EXPECT_EQ(rep.dynamicPass, 6);
    EXPECT_EQ(rep.cases.size(), 1 + 6 * 4);
  }
}
