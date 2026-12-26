#include <gtest/gtest.h>
#include <QXmlStreamReader>
#include "generator/SvgGenerator.h"

namespace {

bool xmlWellFormed(const QString& text) {
  QXmlStreamReader reader(text);
  while (!reader.atEnd()) { reader.readNext(); }
  return !reader.hasError();
}

top::ModuleSource svgModule(const QString& moduleName) {
  top::ModuleSource m;
  m.index = 1;
  m.moduleName = moduleName;
  m.instanceName = "u_su1_m";
  m.fileName = "su1_m.xlsx";
  top::InputRow row;
  row.excelRow = 2;
  row.direction = "output";
  row.bitDepth = "8";
  row.signal = QStringLiteral("q\x01") + QStringLiteral("s");
  row.topNet = "q";
  row.topType = "output";
  row.valid = true;
  row.isNet = true;
  m.rows.append(row);
  return m;
}

}  // namespace

TEST(R3Svg, ControlCharactersAreNeutralizedForXml) {
  const top::ModuleSource m = svgModule(QStringLiteral("m\x01") +
                                        QStringLiteral("od"));
  const QString svg = top::buildBlockSvg(QStringLiteral("t\x01") +
                                         QStringLiteral("op"), {m}, {});
  EXPECT_TRUE(xmlWellFormed(svg)) << svg.toStdString();
  EXPECT_TRUE(svg.contains(QStringLiteral("Top: t op")));
  EXPECT_TRUE(svg.contains(QStringLiteral("m od")));
  EXPECT_TRUE(svg.contains(QStringLiteral("q s : 8")));
  EXPECT_FALSE(svg.contains(QChar(0x01)));
}
