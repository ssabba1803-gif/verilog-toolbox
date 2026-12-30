#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_depsel_v2_util.h"
#include "test_depsel_v2_fix.h"

using namespace top::dsvg;
using namespace dsv2;

TEST(DePselV2, PipelineFlowsLeftToRight) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop(er));
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* ti = nodeOf(d, "@TOP_IN");
  const NodeBox* cam = nodeOf(d, "su1_cam");
  const NodeBox* isp = nodeOf(d, "su2_isp");
  const NodeBox* disp = nodeOf(d, "su3_disp");
  const NodeBox* to = nodeOf(d, "@TOP_OUT");
  ASSERT_NE(ti, nullptr);
  ASSERT_NE(cam, nullptr);
  ASSERT_NE(isp, nullptr);
  ASSERT_NE(disp, nullptr);
  ASSERT_NE(to, nullptr);
  EXPECT_LT(ti->x, cam->x);
  EXPECT_LT(cam->x, isp->x);
  EXPECT_LT(isp->x, disp->x);
  EXPECT_LT(disp->x, to->x);
  EXPECT_NEAR(isp->x - cam->x, kBoxW + kColGap, 0.5);
  EXPECT_NEAR(cam->y, isp->y, 0.5);
  EXPECT_NEAR(disp->y, isp->y, 0.5);
  EXPECT_EQ(countEdges(d, false), 4);
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    const NodeBox& a = d.nodes[e.from];
    const NodeBox& b = d.nodes[e.to];
    EXPECT_TRUE(axisAligned(e.pts));
    EXPECT_EQ(e.arrow, 0);
    EXPECT_NEAR(e.pts.front().x(), a.x + a.w, 0.5);
    EXPECT_NEAR(e.pts.back().x(), b.x, 0.5);
    const QPointF end = e.pts.back();
    const QPointF prev = e.pts[e.pts.size() - 2];
    EXPECT_GT(end.x(), prev.x());
    EXPECT_NEAR(end.y(), prev.y(), 0.5);
  }
}

TEST(DePselV2, BarycenterOrdersBranchAndMerge) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> pre = {
      testutil::makeRow(2, "input", "1", "de_in_i", "de_in", "input"),
      testutil::makeRow(3, "output", "1", "de_ao", "de_a", "wire"),
      testutil::makeRow(4, "output", "1", "de_bo", "de_b", "wire")};
  QVector<top::InputRow> csc = {
      testutil::makeRow(2, "input", "1", "de_ai", "de_a", "wire"),
      testutil::makeRow(3, "output", "1", "de_co", "de_c", "wire")};
  QVector<top::InputRow> gam = {
      testutil::makeRow(2, "input", "1", "de_bi", "de_b", "wire"),
      testutil::makeRow(3, "output", "1", "de_do", "de_d", "wire")};
  QVector<top::InputRow> bl = {
      testutil::makeRow(2, "input", "1", "de_ci", "de_c", "wire"),
      testutil::makeRow(3, "input", "1", "de_di", "de_d", "wire"),
      testutil::makeRow(4, "output", "1", "de_oo", "de_out", "output")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "pre", pre, er),
       testutil::makeModule(2, "csc", csc, er),
       testutil::makeModule(3, "gamma", gam, er),
       testutil::makeModule(4, "blend", bl, er)});
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* p = nodeOf(d, "su1_pre");
  const NodeBox* c = nodeOf(d, "su2_csc");
  const NodeBox* g = nodeOf(d, "su3_gamma");
  const NodeBox* b = nodeOf(d, "su4_blend");
  ASSERT_NE(p, nullptr);
  ASSERT_NE(c, nullptr);
  ASSERT_NE(g, nullptr);
  ASSERT_NE(b, nullptr);
  EXPECT_NEAR(c->x, g->x, 0.5);
  EXPECT_LT(c->y, g->y);
  const double pc = p->y + p->h / 2.0;
  const double mid = (c->y + c->h / 2.0 + g->y + g->h / 2.0) / 2.0;
  EXPECT_NEAR(pc, mid, 0.5);
  EXPECT_LT(p->x, c->x);
  EXPECT_LT(c->x, b->x);
  EXPECT_EQ(countEdges(d, false), 6);
  QVector<double> outYs;
  QVector<double> inYs;
  const int pi = indexOfNode(d, "su1_pre");
  const int bi = indexOfNode(d, "su4_blend");
  for (const EdgeLine& e : d.edges) {
    if (e.from == pi) { outYs.append(e.pts.front().y()); }
    if (e.to == bi) { inYs.append(e.pts.back().y()); }
  }
  ASSERT_EQ(outYs.size(), 2);
  ASSERT_EQ(inYs.size(), 2);
  EXPECT_GT(std::abs(outYs[0] - outYs[1]), 1.0);
  EXPECT_GT(std::abs(inYs[0] - inYs[1]), 1.0);
  EXPECT_FALSE(edgeCrossesBox(d));
  EXPECT_FALSE(labelsOverlap(d));
}

TEST(DePselV2, ApbOnlySplitTopAndBottom) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop(er));
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* apb = nodeOf(d, "su4_apb");
  const NodeBox* dbg = nodeOf(d, "su5_dbg");
  const NodeBox* uart = nodeOf(d, "su6_uart");
  const NodeBox* disp = nodeOf(d, "su3_disp");
  ASSERT_NE(apb, nullptr);
  ASSERT_NE(dbg, nullptr);
  ASSERT_NE(uart, nullptr);
  ASSERT_NE(disp, nullptr);
  EXPECT_EQ(apb->zone, 0);
  EXPECT_TRUE(apb->apbOnly);
  EXPECT_EQ(dbg->zone, 2);
  EXPECT_EQ(uart->zone, 2);
  EXPECT_TRUE(dbg->apbOnly);
  EXPECT_EQ(disp->zone, 1);
  EXPECT_FALSE(disp->apbOnly);
  EXPECT_LE(apb->y + apb->h, d.busY);
  EXPECT_GT(disp->y, d.busY);
  EXPECT_GT(dbg->y, disp->y + disp->h);
  EXPECT_GT(dbg->y, d.pipeBottom);
  EXPECT_NEAR(dbg->y, uart->y, 0.5);
  EXPECT_GT(dbg->x, apb->x);
  EXPECT_GT(d.splitY, d.pipeBottom);
  EXPECT_TRUE(d.hasBottomRail);
  EXPECT_LT(d.rowLineY, dbg->y);
}
