#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_depsel_v2_util.h"
#include "test_depsel_v2_fix.h"

using namespace top::dsvg;
using namespace dsv2;

TEST(DePselV2, PselDropsFromTopBusToBlocks) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop(er));
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* apb = nodeOf(d, "su4_apb");
  const NodeBox* disp = nodeOf(d, "su3_disp");
  const NodeBox* dbg = nodeOf(d, "su5_dbg");
  ASSERT_NE(apb, nullptr);
  ASSERT_NE(disp, nullptr);
  ASSERT_NE(dbg, nullptr);
  EXPECT_TRUE(d.hasBus);
  EXPECT_LT(d.busY, d.pipeTop);
  int toDisp = 0;
  int toDbg = 0;
  for (const EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    const NodeBox& b = d.nodes[e.to];
    EXPECT_TRUE(axisAligned(e.pts));
    EXPECT_EQ(e.arrow, 1);
    EXPECT_NEAR(e.pts.front().y(), apb->y + apb->h, 0.5);
    EXPECT_NEAR(e.pts[1].y(), d.busY, 0.5);
    EXPECT_NEAR(e.pts.back().y(), b.y, 0.5);
    if (b.id == disp->id) {
      toDisp += 1;
      EXPECT_EQ(e.pts.size(), 4);
      EXPECT_NEAR(e.pts[2].y(), d.busY, 0.5);
    }
    if (b.id == dbg->id) {
      toDbg += 1;
      EXPECT_EQ(e.pts.size(), 6);
      EXPECT_NEAR(e.pts[3].y(), d.rowLineY, 0.5);
      EXPECT_NEAR(e.pts[4].y(), d.rowLineY, 0.5);
    }
  }
  EXPECT_EQ(toDisp, 1);
  EXPECT_EQ(toDbg, 1);
  const QString svg = top::buildDePselSvg("top_v", dg);
  EXPECT_TRUE(svg.contains("stroke-dasharray=\"6 4\""));
  EXPECT_TRUE(svg.contains("stroke-width=\"2.8\""));
  EXPECT_TRUE(svg.contains("#7C3AED"));
}

TEST(DePselV2, DeSkipEdgeUsesTopLane) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "input", "1", "de_in_i", "de_in", "input"),
      testutil::makeRow(3, "output", "1", "de_abo", "de_ab", "wire"),
      testutil::makeRow(4, "output", "1", "de_ao", "de_skip", "wire")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "input", "1", "de_abi", "de_ab", "wire"),
      testutil::makeRow(3, "output", "1", "de_bco", "de_bc", "wire")};
  QVector<top::InputRow> c = {
      testutil::makeRow(2, "input", "1", "de_bci", "de_bc", "wire"),
      testutil::makeRow(3, "input", "1", "de_si", "de_skip", "wire"),
      testutil::makeRow(4, "output", "1", "de_oo", "de_out", "output")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "aa", a, er),
       testutil::makeModule(2, "bb", b, er),
       testutil::makeModule(3, "cc", c, er)});
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* na = nodeOf(d, "su1_aa");
  const NodeBox* nc = nodeOf(d, "su3_cc");
  ASSERT_NE(na, nullptr);
  ASSERT_NE(nc, nullptr);
  int skips = 0;
  int adjacent = 0;
  for (const EdgeLine& e : d.edges) {
    EXPECT_TRUE(axisAligned(e.pts));
    if (d.nodes[e.from].id == na->id && d.nodes[e.to].id == nc->id) {
      skips += 1;
      EXPECT_EQ(e.pts.size(), 6);
      EXPECT_LT(e.pts[2].y(), d.pipeTop);
      EXPECT_NEAR(e.pts[2].y(), e.pts[3].y(), 0.5);
      EXPECT_NEAR(e.pts[1].x(), e.pts[2].x(), 0.5);
      EXPECT_NEAR(e.pts[3].x(), e.pts[4].x(), 0.5);
    }
    if (d.nodes[e.to].layer == d.nodes[e.from].layer + 1) {
      adjacent += 1;
      EXPECT_LE(e.pts.size(), 4);
    }
  }
  EXPECT_EQ(skips, 1);
  EXPECT_EQ(adjacent, 4);
  EXPECT_FALSE(edgeCrossesBox(d));
  EXPECT_FALSE(labelsOverlap(d));
}
