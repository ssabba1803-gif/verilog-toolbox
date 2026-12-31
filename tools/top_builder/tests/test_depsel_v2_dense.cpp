#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_depsel_v2_util.h"
#include "test_depsel_v2_fix.h"

using namespace top::dsvg;
using namespace dsv2;

TEST(DePselV2, LabelsNeverOverlapInDenseDiagram) {
  QVector<top::SourceError> er;
  const QVector<top::ModuleSource> a = sampleTop(er);
  const QVector<top::ModuleSource> b = chainBlocks(13);
  const Drawn d1 = layoutDrawn(top::buildDePselDiagram(a), "top_a");
  const Drawn d2 = layoutDrawn(top::buildDePselDiagram(b), "top_b");
  EXPECT_GT(d1.edges.size(), 6);
  EXPECT_GT(d2.edges.size(), 20);
  EXPECT_FALSE(labelsOverlap(d1));
  EXPECT_FALSE(labelsOverlap(d2));
  EXPECT_FALSE(labelHitsBox(d1));
  EXPECT_FALSE(labelHitsBox(d2));
  for (const EdgeLine& e : d1.edges) {
    EXPECT_GE(e.lw, 30.0);
    EXPECT_NEAR(e.lh, kLabelH, 0.01);
    EXPECT_GT(e.lw, textPx(edgeLabelText(e), kLabelFs) - 0.01);
  }
}

TEST(DePselV2, LabelHaloIsWhitePill) {
  QVector<top::SourceError> er;
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop(er));
  const QString svg = top::buildDePselSvg("top_v", dg);
  EXPECT_TRUE(svg.contains("rx=\"9.5\" fill=\"#FFFFFF\""));
  EXPECT_TRUE(svg.contains("stroke-opacity=\"0.55\""));
  EXPECT_TRUE(svg.contains(">cam_de<"));
  EXPECT_TRUE(svg.contains(">isp_de<"));
  EXPECT_TRUE(svg.contains(">psel_isp ×2<"));
}

TEST(DePselV2, NoDeOnlyPselStillLaysOut) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> dm = {
      testutil::makeRow(2, "output", "1", "pa_o", "psel_a", "wire"),
      testutil::makeRow(3, "output", "1", "pb_o", "psel_b", "wire")};
  QVector<top::InputRow> s1 = {
      testutil::makeRow(2, "input", "1", "pa_i", "psel_a", "wire")};
  QVector<top::InputRow> s2 = {
      testutil::makeRow(2, "input", "1", "pb_i", "psel_b", "wire")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "demux", dm, er),
       testutil::makeModule(2, "sink0", s1, er),
       testutil::makeModule(3, "sink1", s2, er)});
  EXPECT_EQ(dg.deSignals, 0);
  EXPECT_EQ(dg.apbSignals, 2);
  const Drawn d = layoutDrawn(dg, "top_apb");
  EXPECT_TRUE(d.hasBus);
  EXPECT_TRUE(d.hasBottomRail);
  EXPECT_EQ(nodeOf(d, "@TOP_IN"), nullptr);
  EXPECT_EQ(nodeOf(d, "@TOP_OUT"), nullptr);
  EXPECT_EQ(countEdges(d, true), 2);
  EXPECT_EQ(countEdges(d, false), 0);
  const NodeBox* dmx = nodeOf(d, "su1_demux");
  ASSERT_NE(dmx, nullptr);
  EXPECT_EQ(dmx->zone, 0);
  for (const NodeBox& n : d.nodes) {
    EXPECT_NE(n.zone, 1);
  }
  EXPECT_GT(d.splitY, d.pipeBottom);
  EXPECT_FALSE(labelsOverlap(d));
  EXPECT_FALSE(labelHitsBox(d));
  EXPECT_FALSE(edgeCrossesBox(d));
  const QString svg = top::buildDePselSvg("top_apb", dg);
  EXPECT_TRUE(svg.endsWith("</svg>\n"));
  EXPECT_TRUE(svg.contains("psel_a"));
  EXPECT_TRUE(svg.contains("psel_b"));
}

TEST(DePselV2, UnconnectedSignalsStayOutOfLayout) {
  QVector<top::SourceError> er;
  QVector<top::InputRow> cam = {
      testutil::makeRow(2, "output", "1", "de_o", "cam_de", "wire"),
      testutil::makeRow(3, "input", "1", "de_const_sel", "4'hF", "const")};
  QVector<top::InputRow> isp = {
      testutil::makeRow(2, "input", "1", "de_i", "cam_de", "wire")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "cam", cam, er),
       testutil::makeModule(2, "isp", isp, er)});
  EXPECT_EQ(dg.unconnCount, 1);
  const Drawn d = layoutDrawn(dg, "top_u");
  EXPECT_EQ(countEdges(d, false), 1);
  EXPECT_FALSE(d.unconnNotes.isEmpty());
  EXPECT_FALSE(labelsOverlap(d));
  const QString svg = top::buildDePselSvg("top_u", dg);
  EXPECT_TRUE(svg.contains("unconnected:"));
  EXPECT_TRUE(svg.contains("de_const_sel"));
}
