#include <gtest/gtest.h>
#include "api/DemuxBuilder.h"
#include "diagram/DemuxDiagram.h"
#include "dmx_test_util.h"

namespace {

apb_demux::DemuxResult templateResult() {
  apb_demux::DemuxResult res;
  apb_demux::buildFromRaw(apb_demux::templateSampleRows(), res);
  return res;
}

}  // namespace

TEST(DmxDiagram, ModuleModelAndSvg) {
  const auto res = templateResult();
  ASSERT_TRUE(res.ok) << res.errorText().toStdString();
  const auto model = apb_demux::buildDiagramModel(res, "A1A", -1);
  EXPECT_FALSE(model.overview);
  EXPECT_EQ(model.moduleName, QStringLiteral("apb_demux_A1A"));
  ASSERT_EQ(model.slaves.size(), 3);
  EXPECT_EQ(model.selectedIndex, -1);
  const QString svg = apb_demux::buildDiagramSvg(model);
  EXPECT_TRUE(svg.startsWith(QStringLiteral("<svg")));
  EXPECT_TRUE(svg.contains(QStringLiteral("apb_demux_A1A")));
  EXPECT_TRUE(svg.contains(QStringLiteral("else: PSLVERR = 0")));
  EXPECT_TRUE(svg.contains(QStringLiteral("M_PSEL")));
  EXPECT_TRUE(svg.contains(QStringLiteral("M_PADDR[15:0]")));
  EXPECT_TRUE(svg.contains(QStringLiteral("M_PREADY")));
  EXPECT_TRUE(svg.contains(QStringLiteral("M_PRDATA[31:0]")));
  EXPECT_TRUE(svg.contains(QStringLiteral("M_PSLVERR")));
  EXPECT_TRUE(svg.contains(QStringLiteral(">AAA<")));
  EXPECT_TRUE(svg.contains(QStringLiteral(">BBB<")));
  EXPECT_TRUE(svg.contains(QStringLiteral(">CCC<")));
  EXPECT_TRUE(svg.contains(QStringLiteral("PSEL_BBB")));
  EXPECT_TRUE(svg.contains(QStringLiteral("0x0400~0x07FF")));
  EXPECT_TRUE(svg.contains(QStringLiteral("PREADY · PRDATA · PSLVERR")));
  EXPECT_FALSE(svg.contains(QStringLiteral("#F5F3FF")));
}

TEST(DmxDiagram, SelectedSlaveHighlighted) {
  const auto res = templateResult();
  const auto model = apb_demux::buildDiagramModel(res, "A1A", 1);
  EXPECT_EQ(model.selectedIndex, 1);
  const QString svg = apb_demux::buildDiagramSvg(model);
  EXPECT_TRUE(svg.contains(QStringLiteral("fill=\"#F5F3FF\"")));
  EXPECT_TRUE(svg.contains(QStringLiteral("stroke=\"#7C3AED\"")));
}

TEST(DmxDiagram, SelectionIgnoredForOtherSubTop) {
  const auto res = templateResult();
  const auto model = apb_demux::buildDiagramModel(res, "A1B", 1);
  EXPECT_EQ(model.selectedIndex, -1);
}

TEST(DmxDiagram, OverviewShowsEverySubTop) {
  const auto res = templateResult();
  const auto model = apb_demux::buildDiagramModel(res, "", -1);
  EXPECT_TRUE(model.overview);
  EXPECT_EQ(model.subTops.size(), 7);
  const QString svg = apb_demux::buildDiagramSvg(model);
  EXPECT_TRUE(svg.contains(QStringLiteral("전체 SubTop 7개")));
  for (const QString& sub : res.subTops) {
    EXPECT_TRUE(svg.contains(QStringLiteral("apb_demux_") + sub));
  }
  EXPECT_TRUE(svg.contains(QStringLiteral("3 slaves")));
}

TEST(DmxDiagram, ManySlavesStillRendered) {
  QVector<apb_demux::RawRow> rows;
  for (int i = 0; i < 12; ++i) {
    const QString alg = QString("SL%1").arg(i);
    const int base = i * 0x100;
    rows << apb_demux_test::mkRow(
        i + 2, "BIG", alg,
        QString("0x%1").arg(base, 4, 16, QLatin1Char('0')),
        QString("0x%1").arg(base + 0xFF, 4, 16, QLatin1Char('0')));
  }
  apb_demux::DemuxResult res;
  ASSERT_TRUE(apb_demux::buildFromRaw(rows, res));
  const auto model = apb_demux::buildDiagramModel(res, "BIG", 11);
  EXPECT_EQ(model.slaves.size(), 12);
  EXPECT_EQ(model.selectedIndex, 11);
  const QString svg = apb_demux::buildDiagramSvg(model);
  for (int i = 0; i < 12; ++i) {
    EXPECT_TRUE(svg.contains(QStringLiteral(">SL%1<").arg(i)));
  }
}

TEST(DmxDiagram, UnknownSubTopFallsBackToFirst) {
  const auto res = templateResult();
  const auto model = apb_demux::buildDiagramModel(res, "NOPE", -1);
  EXPECT_EQ(model.subTop, QStringLiteral("A1A"));
  EXPECT_EQ(model.slaves.size(), 3);
}
