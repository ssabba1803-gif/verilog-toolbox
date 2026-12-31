#include <gtest/gtest.h>
#include <QString>
#include <QStringList>
#include <QXmlStreamReader>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "test_util.h"

namespace {

bool xmlWellFormed(const QString& text) {
  QXmlStreamReader reader(text);
  while (!reader.atEnd()) { reader.readNext(); }
  return !reader.hasError();
}

QVector<top::ModuleSource> sampleModules() {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> cam = {
      testutil::makeRow(2, "input", "1", "de_cfg_i", "de_cfg", "input"),
      testutil::makeRow(3, "output", "1", "cam_de_o", "cam_de", "wire"),
      testutil::makeRow(4, "input", "4", "de_cfg_sel", "4'hF", "const")};
  QVector<top::InputRow> isp = {
      testutil::makeRow(2, "input", "1", "de_i", "cam_de", "wire"),
      testutil::makeRow(3, "output", "1", "de_o", "de_mid", "wire"),
      testutil::makeRow(4, "output", "1", "apb_psel_o", "psel_isp",
                        "wire")};
  QVector<top::InputRow> apb = {
      testutil::makeRow(2, "input", "1", "psel_i", "psel_isp", "wire"),
      testutil::makeRow(3, "output", "1", "psel_uart_o", "psel_uart",
                        "wire"),
      testutil::makeRow(4, "output", "1", "psel_spi_o", "psel_spi",
                        "wire")};
  QVector<top::InputRow> disp = {
      testutil::makeRow(2, "input", "1", "de_mid_i", "de_mid", "wire"),
      testutil::makeRow(3, "input", "1", "psel_uart_i", "psel_uart",
                        "wire")};
  QVector<top::InputRow> spi = {
      testutil::makeRow(2, "input", "1", "psel_spi_i", "psel_spi",
                        "wire")};
  QVector<top::InputRow> uart = {
      testutil::makeRow(2, "input", "1", "psel_uart_i", "psel_uart",
                        "wire")};
  return {testutil::makeModule(1, "cam", cam, errors),
          testutil::makeModule(2, "isp", isp, errors),
          testutil::makeModule(3, "apb", apb, errors),
          testutil::makeModule(4, "disp", disp, errors),
          testutil::makeModule(5, "spi", spi, errors),
          testutil::makeModule(6, "uart", uart, errors)};
}

const top::DePselSignal* findLink(const top::DePselDiagram& dg,
                                  const QString& name) {
  for (const top::DePselSignal& s : dg.links) {
    if (s.name == name) { return &s; }
  }
  return nullptr;
}

}  // namespace

TEST(DePselDiagram, CollectsDeAndPselLinksOnly) {
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleModules());
  EXPECT_EQ(dg.links.size(), 6);
  EXPECT_EQ(dg.deSignals, 3);
  EXPECT_EQ(dg.apbSignals, 3);
  EXPECT_EQ(dg.multiCount, 1);
  EXPECT_EQ(dg.unconnCount, 1);
  const top::DePselSignal* camDe = findLink(dg, "cam_de");
  ASSERT_NE(camDe, nullptr);
  EXPECT_TRUE(camDe->de);
  EXPECT_FALSE(camDe->apb);
  EXPECT_EQ(camDe->drivers, QStringList{"su1_cam"});
  EXPECT_EQ(camDe->loads, QStringList{"su2_isp"});
  const top::DePselSignal* uart = findLink(dg, "psel_uart");
  ASSERT_NE(uart, nullptr);
  EXPECT_TRUE(uart->apb);
  EXPECT_TRUE(uart->multi);
  EXPECT_EQ(uart->fanout, 2);
  EXPECT_EQ(uart->loads.size(), 2);
  const top::DePselSignal* cfg = findLink(dg, "de_cfg");
  ASSERT_NE(cfg, nullptr);
  EXPECT_EQ(cfg->topType, QString("input"));
  EXPECT_EQ(cfg->loads, QStringList{"su1_cam"});
  EXPECT_FALSE(cfg->unconnected);
  bool hasMode = false;
  for (const QString& u : dg.unconnected) {
    if (u.contains("de_cfg_sel") && u.contains("su1_cam")) { hasMode = true; }
  }
  EXPECT_TRUE(hasMode);
}

TEST(DePselDiagram, SvgHasFullNamesBoxesAndHighlight) {
  const top::DePselDiagram dg = top::buildDePselDiagram(sampleModules());
  const QString svg = top::buildDePselSvg("top_v", dg);
  EXPECT_TRUE(xmlWellFormed(svg)) << svg.toStdString();
  EXPECT_TRUE(svg.contains("Top: top_v"));
  EXPECT_TRUE(svg.contains("cam_de"));
  EXPECT_TRUE(svg.contains("psel_uart"));
  EXPECT_TRUE(svg.contains("su1_cam"));
  EXPECT_TRUE(svg.contains("su2_isp"));
  EXPECT_TRUE(svg.contains("#7C3AED"));
  EXPECT_TRUE(svg.contains("×2"));
  EXPECT_TRUE(svg.contains("unconnected:"));
  EXPECT_TRUE(svg.contains("de_cfg_sel"));
  const QString hl = top::buildDePselSvg("top_v", dg, "su2_isp");
  EXPECT_TRUE(hl.contains("fill=\"#F5F3FF\""));
  EXPECT_TRUE(hl.contains("stroke-width=\"2.6\""));
}

TEST(DePselDiagram, EmptyWhenNoMatch) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> rows = {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
      testutil::makeRow(3, "output", "8", "pix_out", "pix_out", "output")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "vid", rows, errors)});
  EXPECT_TRUE(dg.empty());
  EXPECT_TRUE(top::buildDePselSvg("top_v", dg).isEmpty());
}

TEST(DePselDiagram, PselMatchesCaseInsensitive) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> rows = {
      testutil::makeRow(2, "output", "1", "o", "PSEL_X", "wire"),
      testutil::makeRow(3, "input", "1", "i", "PSEL_X", "wire")};
  const top::DePselDiagram dg = top::buildDePselDiagram(
      {testutil::makeModule(1, "aa", rows, errors),
       testutil::makeModule(2, "bb", {rows[1]}, errors)});
  EXPECT_EQ(dg.apbSignals, 1);
  ASSERT_NE(findLink(dg, "PSEL_X"), nullptr);
}
