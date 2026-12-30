#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_depsel_v2_util.h"
#include "test_util.h"

using namespace top::dsvg;
using namespace dsv2;

namespace {
QVector<top::ModuleSource> stackedTop(QVector<top::SourceError>& er) {
  QVector<top::InputRow> apb = {
      testutil::makeRow(2, "output", "1", "pa_o", "psel_csc", "wire"),
      testutil::makeRow(3, "output", "1", "pb_o", "psel_gam", "wire"),
      testutil::makeRow(4, "output", "1", "pc_o", "psel_sys", "wire")};
  QVector<top::InputRow> pre = {
      testutil::makeRow(2, "input", "1", "de_i", "de_in", "input"),
      testutil::makeRow(3, "output", "1", "de_a_o", "de_a", "wire"),
      testutil::makeRow(4, "output", "1", "de_b_o", "de_b", "wire")};
  QVector<top::InputRow> csc = {
      testutil::makeRow(2, "input", "1", "de_i", "de_a", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "de_out", "output"),
      testutil::makeRow(4, "input", "1", "psel_i", "psel_csc", "wire")};
  QVector<top::InputRow> gam = {
      testutil::makeRow(2, "input", "1", "de_i", "de_b", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "de_gam_out", "output"),
      testutil::makeRow(4, "input", "1", "psel_i", "psel_gam", "wire")};
  QVector<top::InputRow> sys = {
      testutil::makeRow(2, "input", "1", "psel_i", "psel_sys", "wire")};
  return {testutil::makeModule(1, "apb_demux", apb, er),
          testutil::makeModule(2, "pre", pre, er),
          testutil::makeModule(3, "csc", csc, er),
          testutil::makeModule(4, "gamma", gam, er),
          testutil::makeModule(5, "sys_reg", sys, er)};
}

bool pillCoversDrop(const Drawn& d, const EdgeLine& e) {
  const double x = e.pts.at(2).x();
  const double y1 = e.pts.at(2).y();
  const double y2 = e.pts.at(e.pts.size() - 1).y();
  const double top = std::min(y1, y2);
  const double bot = std::max(y1, y2);
  for (const EdgeLine& l : d.edges) {
    if (l.apb) { continue; }
    const QRectF r = labelRect(l);
    const bool xHit = x > r.left() - 1.5 && x < r.right() + 1.5;
    const bool yHit = r.bottom() > top && r.top() < bot;
    if (xHit && yHit) { return true; }
  }
  return false;
}
}  // namespace

TEST(DePselV2Polish, CoveredDropHugsTargetAndAvoidsPills) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(stackedTop(er));
  EXPECT_TRUE(er.isEmpty());
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* csc = nodeOf(d, "su3_csc");
  const NodeBox* gam = nodeOf(d, "su4_gamma");
  ASSERT_NE(csc, nullptr);
  ASSERT_NE(gam, nullptr);
  EXPECT_NEAR(csc->x, gam->x, 0.5);
  EXPECT_LT(csc->y, gam->y);
  int drops = 0;
  for (const EdgeLine& e : d.edges) {
    if (!e.apb || d.nodes[e.to].id != gam->id) { continue; }
    drops += 1;
    EXPECT_TRUE(axisAligned(e.pts));
    EXPECT_EQ(e.arrow, 0);
    EXPECT_EQ(e.pts.size(), 5);
    EXPECT_NEAR(e.pts.at(2).x(), gam->x - 12.0, 0.1);
    EXPECT_NEAR(e.pts.at(3).x(), e.pts.at(2).x(), 0.1);
    EXPECT_NEAR(e.pts.back().x(), gam->x, 0.5);
    EXPECT_NEAR(e.pts.back().y(), gam->y + gam->h / 2.0, 0.5);
    EXPECT_FALSE(pillCoversDrop(d, e));
  }
  EXPECT_EQ(drops, 1);
  EXPECT_FALSE(labelsOverlap(d));
  EXPECT_FALSE(labelHitsBox(d));
  EXPECT_FALSE(edgeCrossesBox(d));
}

TEST(DePselV2Polish, BottomRailCaptionClearance) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(stackedTop(er));
  const Drawn d = layoutDrawn(dg, "top_v");
  EXPECT_TRUE(d.hasBottomRail);
  ASSERT_GT(d.splitY, d.pipeBottom);
  const double capGapTop = d.rowLineY - d.splitY;
  EXPECT_GE(capGapTop, 34.0);
  EXPECT_LE(capGapTop, 40.0);
  const NodeBox* sys = nodeOf(d, "su5_sys_reg");
  ASSERT_NE(sys, nullptr);
  EXPECT_NEAR(sys->y - d.rowLineY, 30.0, 0.5);
  const QString svg = top::buildDePselSvg("top_v", dg);
  const double capX = d.trunkX + 14.0;
  EXPECT_TRUE(svg.contains("x=\"" + num(capX) + "\" y=\"" +
                           num(d.splitY + 22.0) + "\""));
  EXPECT_GE(capX - d.trunkX, 10.0);
  for (const EdgeLine& e : d.edges) {
    if (!e.apb || d.nodes[e.to].id != sys->id) { continue; }
    EXPECT_GE(labelRect(e).top() - d.rowLineY, 4.0);
    EXPECT_GE(sys->y - labelRect(e).bottom(), 4.0);
  }
}
