#include <gtest/gtest.h>
#include <QXmlStreamReader>
#include "generator/SvgGenerator.h"
#include "validator/NetValidator.h"
#include "test_util.h"

namespace {

bool xmlWellFormed(const QString& text) {
  QXmlStreamReader reader(text);
  while (!reader.atEnd()) { reader.readNext(); }
  return !reader.hasError();
}

top::ModuleSource manualModule(const QString& name) {
  top::ModuleSource m;
  m.index = 1;
  m.moduleName = name;
  m.instanceName = "u_su1_x";
  m.fileName = "su1_x.xlsx";
  top::InputRow row;
  row.excelRow = 2;
  row.direction = "output";
  row.bitDepth = "8";
  row.signal = "q\"'";
  row.topNet = "q";
  row.topType = "output";
  row.valid = true;
  row.isNet = true;
  m.rows.append(row);
  return m;
}

}  // namespace

TEST(SvgDiagram, ValidXmlWithWiresModulesAndPorts) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "8", "a", "data_in", "input"),
      testutil::makeRow(3, "output", "8", "y", "mid", "wire"),
      testutil::makeRow(4, "input", "1", "flag", "NC", "")};
  QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire"),
      testutil::makeRow(3, "output", "8", "q", "data_out", "output")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", r1, errors),
      testutil::makeModule(2, "m2", r2, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty());
  const QString svg = top::buildBlockSvg("top", mods, chk.nets);
  EXPECT_TRUE(xmlWellFormed(svg)) << svg.toStdString();
  EXPECT_TRUE(svg.startsWith("<?xml version=\"1.0\""));
  EXPECT_TRUE(svg.contains("<svg xmlns="));
  EXPECT_TRUE(svg.endsWith("</svg>\n"));
  EXPECT_TRUE(svg.contains("Top: top"));
  EXPECT_TRUE(svg.contains("m1 · u_su1_m1"));
  EXPECT_TRUE(svg.contains("m2 · u_su2_m2"));
  EXPECT_TRUE(svg.contains("data_in : 8"));
  EXPECT_TRUE(svg.contains("data_out : 8"));
  EXPECT_TRUE(svg.contains("flag : NC"));
  EXPECT_TRUE(svg.contains("<polyline"));
  EXPECT_TRUE(svg.contains("#0969DA"));
  EXPECT_TRUE(svg.contains("#BF8700"));
  EXPECT_TRUE(svg.contains("#8250DF"));
}

TEST(SvgDiagram, EscapesXmlSpecialCharacters) {
  const top::ModuleSource m = manualModule("m<&>");
  const QString svg = top::buildBlockSvg("t<&>\"", {m}, {});
  EXPECT_TRUE(xmlWellFormed(svg)) << svg.toStdString();
  EXPECT_TRUE(svg.contains("Top: t&lt;&amp;&gt;&quot;"));
  EXPECT_TRUE(svg.contains("m&lt;&amp;&gt;"));
  EXPECT_TRUE(svg.contains("q&quot;&#39;"));
  EXPECT_FALSE(svg.contains("Top: t<&>"));
  EXPECT_TRUE(svg.contains("not a physical/timing view"));
}
