#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_util.h"

namespace {

using namespace top::dsvg;

const NodeBox* findNode(const Drawn& d, const QString& id) {
  for (const NodeBox& n : d.nodes) {
    if (n.id == id) { return &n; }
  }
  return nullptr;
}

QVector<top::ModuleSource> sampleTop() {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> cam = {
      testutil::makeRow(2, "input", "1", "de_cfg_i", "de_cfg", "input"),
      testutil::makeRow(3, "output", "1", "de_o", "cam_de", "wire")};
  QVector<top::InputRow> isp = {
      testutil::makeRow(2, "input", "1", "de_i", "cam_de", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "isp_de", "wire")};
  QVector<top::InputRow> disp = {
      testutil::makeRow(2, "input", "1", "de_i", "isp_de", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "out_de", "output"),
      testutil::makeRow(4, "input", "1", "psel_i", "psel_isp", "wire")};
  QVector<top::InputRow> apb = {
      testutil::makeRow(2, "output", "1", "psel_isp_o", "psel_isp",
                        "wire"),
      testutil::makeRow(3, "output", "1", "psel_uart_o", "psel_uart",
                        "wire")};
  QVector<top::InputRow> dbg = {
      testutil::makeRow(2, "input", "1", "psel_i", "psel_isp", "wire")};
  QVector<top::InputRow> uart = {
      testutil::makeRow(2, "input", "1", "psel_i", "psel_uart", "wire")};
  return {testutil::makeModule(1, "cam", cam, errors),
          testutil::makeModule(2, "isp", isp, errors),
          testutil::makeModule(3, "disp", disp, errors),
          testutil::makeModule(4, "apb", apb, errors),
          testutil::makeModule(5, "dbg", dbg, errors),
          testutil::makeModule(6, "uart", uart, errors)};
}

}  // namespace

TEST(DePselDiagram, VerticalSpineTopToBottom) {
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop());
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* ti = findNode(d, "@TOP_IN");
  const NodeBox* cam = findNode(d, "su1_cam");
  const NodeBox* isp = findNode(d, "su2_isp");
  const NodeBox* disp = findNode(d, "su3_disp");
  const NodeBox* to = findNode(d, "@TOP_OUT");
  ASSERT_NE(ti, nullptr);
  ASSERT_NE(cam, nullptr);
  ASSERT_NE(isp, nullptr);
  ASSERT_NE(disp, nullptr);
  ASSERT_NE(to, nullptr);
  EXPECT_LT(ti->y, cam->y);
  EXPECT_LT(cam->y, isp->y);
  EXPECT_LT(isp->y, disp->y);
  EXPECT_LT(disp->y, to->y);
  const double cx = ti->x + ti->w / 2.0;
  EXPECT_NEAR(cam->x + cam->w / 2.0, cx, 0.5);
  EXPECT_NEAR(isp->x + isp->w / 2.0, cx, 0.5);
  EXPECT_NEAR(disp->x + disp->w / 2.0, cx, 0.5);
  EXPECT_NEAR(to->x + to->w / 2.0, cx, 0.5);
  int deEdges = 0;
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    deEdges += 1;
    EXPECT_EQ(e.arrow, 0);
    EXPECT_LT(e.y1, e.y2);
    EXPECT_NEAR(e.x1, e.x2, 0.5);
  }
  EXPECT_EQ(deEdges, 4);
}

TEST(DePselDiagram, ApbRoutesViaSideColumn) {
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleTop());
  const Drawn d = layoutDrawn(dg, "top_v");
  const NodeBox* disp = findNode(d, "su3_disp");
  const NodeBox* apb = findNode(d, "su4_apb");
  const NodeBox* dbg = findNode(d, "su5_dbg");
  const NodeBox* uart = findNode(d, "su6_uart");
  ASSERT_NE(disp, nullptr);
  ASSERT_NE(apb, nullptr);
  ASSERT_NE(dbg, nullptr);
  ASSERT_NE(uart, nullptr);
  EXPECT_EQ(apb->side, -1);
  EXPECT_EQ(dbg->side, -1);
  EXPECT_EQ(uart->side, -1);
  EXPECT_LT(apb->x + apb->w, disp->x);
  int apbEdges = 0;
  for (const EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    apbEdges += 1;
    EXPECT_NE(e.arrow, 0);
    EXPECT_GT(e.laneX, apb->x + apb->w);
    EXPECT_LT(e.laneX, disp->x);
    EXPECT_NEAR(e.lx, 319.0, 0.5);
  }
  EXPECT_EQ(apbEdges, 3);
  const QString svg = top::buildDePselSvg("top_v", dg);
  EXPECT_TRUE(svg.contains("×2"));
  EXPECT_TRUE(svg.contains("L "));
}

TEST(DePselDiagram, DeEdgeSpanningRowsArcsSideways) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "output", "1", "de_o", "de_mid1", "wire")};
  QVector<top::InputRow> b = {
      testutil::makeRow(2, "input", "1", "de_i", "de_mid1", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "de_mid2", "wire")};
  QVector<top::InputRow> c = {
      testutil::makeRow(2, "input", "1", "de_i", "de_mid1", "wire"),
      testutil::makeRow(3, "input", "1", "de_j", "de_mid2", "wire")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "aa", a, errors),
       testutil::makeModule(2, "bb", b, errors),
       testutil::makeModule(3, "cc", c, errors)});
  const Drawn d = layoutDrawn(dg, "top_v");
  int arcs = 0;
  for (const EdgeLine& e : d.edges) {
    if (e.arc) { arcs += 1; }
  }
  EXPECT_EQ(arcs, 1);
}
