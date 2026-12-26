#include <gtest/gtest.h>
#include "generator/CHeaderGenerator.h"
#include "test_util.h"

namespace {

QString lineWith(const QString& text, const QString& needle) {
  for (const QString& line : text.split('\n')) {
    if (line.contains(needle)) { return line; }
  }
  return QString();
}

QString headerFor(apb::MapDocument& doc, const QString& module) {
  const apb::ValidationResult result = testutil::validate(doc, module);
  if (!result.ok()) {
    ADD_FAILURE() << result.errors.first().toText().toStdString();
    return QString();
  }
  return apb::CHeaderGenerator::generate(result.design, module);
}

}  // namespace

TEST(CHeader, GuardLaneRulesAndMacrosFromBaseDoc) {
  apb::MapDocument doc = testutil::baseDoc();
  const QString h = headerFor(doc, "my_regs");
  EXPECT_TRUE(h.contains("#ifndef MY_REGS_REGS_H"));
  EXPECT_TRUE(h.contains("#define MY_REGS_REGS_H"));
  EXPECT_TRUE(h.contains("#endif /* MY_REGS_REGS_H */"));
  EXPECT_TRUE(h.contains("0xDDCCBBAA"));
  EXPECT_TRUE(h.contains("little-endian"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_ADDR").endsWith("0x000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_SHIFT").endsWith("0u"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_MASK").endsWith("0x000000FFu"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_INIT").endsWith("0x00000000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_RO").endsWith("0u"));
  EXPECT_TRUE(lineWith(h, "BYTE_002_ADDR").endsWith("0x000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_002_SHIFT").endsWith("16u"));
  EXPECT_TRUE(lineWith(h, "BYTE_002_MASK").endsWith("0x00FF0000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_002_INIT").endsWith("0x00000000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_002_RO").endsWith("1u"));
  EXPECT_TRUE(lineWith(h, "MY_REGS_REGA_MASK").endsWith("0x000000FFu"));
  EXPECT_TRUE(lineWith(h, "MY_REGS_REGA_RO").endsWith("0u"));
  EXPECT_TRUE(lineWith(h, "MY_REGS_CFGA_SHIFT").endsWith("16u"));
  EXPECT_TRUE(lineWith(h, "MY_REGS_CFGA_MASK").endsWith("0x00FF0000u"));
  EXPECT_TRUE(lineWith(h, "MY_REGS_CFGA_INIT").endsWith("0x00000000u"));
  EXPECT_TRUE(lineWith(h, "MY_REGS_CFGA_RO").endsWith("1u"));
  EXPECT_TRUE(h.contains("big-endian across I2C addresses"));
}

TEST(CHeader, Address511BoundaryAndReadOnlyInit) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(508, "[7:0] lo"));
  doc.rows.append(testutil::makeRow(511, "[7:0] hi", "171"));
  doc.rows.append(testutil::makeRow(0, "[7:0] stat", "5", "O"));
  const QString h = headerFor(doc, "m");
  EXPECT_TRUE(lineWith(h, "BYTE_511_ADDR").endsWith("0x1FCu"));
  EXPECT_TRUE(lineWith(h, "BYTE_511_SHIFT").endsWith("24u"));
  EXPECT_TRUE(lineWith(h, "BYTE_511_MASK").endsWith("0xFF000000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_511_INIT").endsWith("0xAB000000u"));
  EXPECT_TRUE(lineWith(h, "BYTE_511_RO").endsWith("0u"));
  EXPECT_TRUE(lineWith(h, "BYTE_508_ADDR").endsWith("0x1FCu"));
  EXPECT_TRUE(lineWith(h, "BYTE_508_MASK").endsWith("0x000000FFu"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_INIT").endsWith("0x00000005u"));
  EXPECT_TRUE(lineWith(h, "BYTE_000_RO").endsWith("1u"));
  EXPECT_TRUE(lineWith(h, "M_STAT_INIT").endsWith("0x00000005u"));
  EXPECT_TRUE(lineWith(h, "M_STAT_RO").endsWith("1u"));
}

TEST(CHeader, MultiWordSignalSplitsPerWordSegments) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(3, "[7:0] big[15:8]"));
  doc.rows.append(testutil::makeRow(4, "[7:0] big[7:0]"));
  const QString h = headerFor(doc, "my");
  EXPECT_TRUE(lineWith(h, "MY_BIG_W000_ADDR").endsWith("0x000u"));
  EXPECT_TRUE(lineWith(h, "MY_BIG_W000_SHIFT").endsWith("24u"));
  EXPECT_TRUE(lineWith(h, "MY_BIG_W000_MASK").endsWith("0xFF000000u"));
  EXPECT_TRUE(lineWith(h, "MY_BIG_W004_ADDR").endsWith("0x004u"));
  EXPECT_TRUE(lineWith(h, "MY_BIG_W004_SHIFT").endsWith("0u"));
  EXPECT_TRUE(lineWith(h, "MY_BIG_W004_MASK").endsWith("0x000000FFu"));
  EXPECT_TRUE(lineWith(h, "MY_BIG_W004_INIT").endsWith("0x00000000u"));
}
