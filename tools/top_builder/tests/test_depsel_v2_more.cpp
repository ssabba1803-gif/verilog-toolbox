#include <gtest/gtest.h>
#include <algorithm>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_depsel_v2_util.h"
#include "test_depsel_v2_fix.h"

using namespace top::dsvg;
using namespace dsv2;

TEST(DePselV2, PselThirteenBlocksDynamicWidth) {
  const QVector<top::ModuleSource> mods = chainBlocks(13);
  const top::DePselDiagram dg = top::buildDePselDiagram(mods);
  EXPECT_EQ(dg.apbSignals, 13);
  EXPECT_EQ(dg.deSignals, 14);
  const Drawn d = layoutDrawn(dg, "top_13");
  EXPECT_TRUE(d.hasBus);
  EXPECT_EQ(countEdges(d, true), 13);
  EXPECT_EQ(countEdges(d, false), 14);
  EXPECT_FALSE(d.hasBottomRail);
  QVector<double> xs;
  double blockY = -1.0;
  for (const NodeBox& n : d.nodes) {
    if (n.zone == 1 && !n.top) {
      blockY = blockY < 0.0 ? n.y : blockY;
      EXPECT_NEAR(n.y, blockY, 0.5);
    }
  }
  for (const EdgeLine& e : d.edges) {
    EXPECT_TRUE(axisAligned(e.pts));
    if (e.apb) {
      xs.append(e.pts.back().x());
      EXPECT_EQ(e.arrow, 1);
      EXPECT_LT(d.busY, e.pts.back().y());
    }
  }
  std::sort(xs.begin(), xs.end());
  const int distinct =
      static_cast<int>(std::unique(xs.begin(), xs.end()) - xs.begin());
  EXPECT_EQ(distinct, 13);
  EXPECT_GT(d.width, 3000.0);
  EXPECT_FALSE(labelsOverlap(d));
  EXPECT_FALSE(labelHitsBox(d));
  EXPECT_FALSE(edgeCrossesBox(d));
  const QString svg = top::buildDePselSvg("top_13", dg);
  EXPECT_TRUE(svg.contains("psel_12"));
  EXPECT_TRUE(svg.contains("su14_blk12"));
}

TEST(DePselV2, PselFanoutMultiplierAndTwoDrops) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop(er));
  const Drawn d = layoutDrawn(dg, "top_v");
  int fanEdges = 0;
  for (const EdgeLine& e : d.edges) {
    if (!e.apb || e.label != "psel_isp") { continue; }
    fanEdges += 1;
    EXPECT_TRUE(e.multi);
    EXPECT_EQ(e.fanout, 2);
    EXPECT_EQ(edgeLabelText(e), QString("psel_isp ×2"));
  }
  EXPECT_EQ(fanEdges, 2);
  const QString svg = top::buildDePselSvg("top_v", dg);
  EXPECT_TRUE(svg.contains("×2"));
}

TEST(DePselV2, HighlightDimsUnrelatedElements) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop(er));
  const QString base = top::buildDePselSvg("top_v", dg);
  EXPECT_FALSE(base.contains("opacity=\"0.18\""));
  const QString hl = top::buildDePselSvg("top_v", dg, "su2_isp");
  EXPECT_TRUE(hl.contains("opacity=\"0.18\""));
  EXPECT_TRUE(hl.contains("fill=\"#F5F3FF\""));
  EXPECT_TRUE(hl.contains("stroke-width=\"2.6\""));
  const QString dimPre =
      "opacity=\"0.18\" font-family=\"Arial, Helvetica, sans-serif\">";
  EXPECT_TRUE(hl.contains(dimPre + "su4_apb<"));
  EXPECT_FALSE(hl.contains(dimPre + "su2_isp<"));
  EXPECT_TRUE(hl.contains(
      "stroke-width=\"2.8\" stroke-linecap=\"round\" opacity=\"0.18\"/>"));
  const QString hl2 = top::buildDePselSvg("top_v", dg, "su3_disp");
  EXPECT_TRUE(hl2.contains("stroke-width=\"2.8\" stroke-linecap=\"round\"/>"));
  EXPECT_FALSE(hl2.contains(dimPre + "su3_disp<"));
}

TEST(DePselV2, DynamicSvgSizeAndViewBox) {
  QVector<top::SourceError> er;
  const top::DePselDiagram small = top::buildDePselDiagram(sampleTop(er));
  const Drawn ds = layoutDrawn(small, "top_v");
  EXPECT_GE(ds.width, kMinW);
  EXPECT_GE(ds.height, kMinH);
  const QString svg = top::buildDePselSvg("top_v", small);
  const QString vb = "viewBox=\"0 0 " + num(ds.width) + " " + num(ds.height);
  EXPECT_TRUE(svg.contains(vb));
  EXPECT_TRUE(svg.contains("width=\"" + num(ds.width) + "\" height=\"" +
                           num(ds.height) + "\""));
  const top::DePselDiagram big = top::buildDePselDiagram(chainBlocks(13));
  const Drawn db = layoutDrawn(big, "top_13");
  EXPECT_GT(db.width, ds.width * 2.0);
  EXPECT_GE(db.height, kMinH);
  const QString svgB = top::buildDePselSvg("top_13", big);
  EXPECT_TRUE(svgB.contains("Top: top_13"));
  EXPECT_TRUE(svgB.contains(
      "viewBox=\"0 0 " + num(db.width) + " " + num(db.height)));
}

TEST(DePselV2, AllEdgesOrthogonalAndAvoidBoxes) {
  QVector<top::SourceError> er;
  const QVector<top::ModuleSource> m1 = sampleTop(er);
  const QVector<top::ModuleSource> m2 = chainBlocks(6);
  const top::DePselDiagram d1 = top::buildDePselDiagram(m1);
  const top::DePselDiagram d2 = top::buildDePselDiagram(m2);
  const Drawn a = layoutDrawn(d1, "top_a");
  const Drawn b = layoutDrawn(d2, "top_b");
  for (const EdgeLine& e : a.edges) { EXPECT_TRUE(axisAligned(e.pts)); }
  for (const EdgeLine& e : b.edges) { EXPECT_TRUE(axisAligned(e.pts)); }
  EXPECT_FALSE(edgeCrossesBox(a));
  EXPECT_FALSE(edgeCrossesBox(b));
  EXPECT_FALSE(labelsOverlap(a));
  EXPECT_FALSE(labelsOverlap(b));
  EXPECT_FALSE(labelHitsBox(a));
  EXPECT_FALSE(labelHitsBox(b));
}
