#include <gtest/gtest.h>
#include "generator/SpecDocGenerator.h"
#include "test_util.h"

namespace {

apb::RtlDesign escapedDesign() {
  apb::RtlDesign design;
  design.bytes[0].used = true;
  design.bytes[0].initial = 0;
  apb::RtlBit bit;
  bit.mapped = true;
  bit.signal = QString("q<&|");
  bit.sigBit = 0;
  design.bytes[0].bits[0] = bit;
  apb::RtlSignal sig;
  sig.name = QString("q<&|");
  sig.direction = QString("output");
  design.ports.append(sig);
  return design;
}

}  // namespace

TEST(SpecDoc, HtmlContainsRulesAndRegisterRows) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "my_regs");
  ASSERT_TRUE(result.ok());
  const QString html =
      apb::SpecDocGenerator::generateHtml(result.design, "my_regs");
  EXPECT_TRUE(html.contains("<!DOCTYPE html>"));
  EXPECT_TRUE(html.contains("my_regs"));
  EXPECT_TRUE(html.contains("0xDDCCBBAA"));
  EXPECT_TRUE(html.contains("0x000"));
  EXPECT_TRUE(html.contains("0x1FC"));
  EXPECT_TRUE(html.contains("little-endian"));
  EXPECT_TRUE(html.contains("internal (REG_regA)"));
  EXPECT_TRUE(html.contains("cfgA[15:8]"));
  EXPECT_TRUE(html.contains("input"));
  EXPECT_TRUE(html.contains("0x12"));
  EXPECT_TRUE(html.contains("<th>Read Only</th>"));
  EXPECT_TRUE(html.contains("</table>"));
}

TEST(SpecDoc, HtmlEscapesSpecialCharacters) {
  const apb::RtlDesign design = escapedDesign();
  const QString html =
      apb::SpecDocGenerator::generateHtml(design, "m<&>\"'");
  EXPECT_TRUE(html.contains("m&lt;&amp;&gt;&quot;&#39;"));
  EXPECT_TRUE(html.contains("q&lt;&amp;|"));
  EXPECT_FALSE(html.contains("<title>m<&>"));
  EXPECT_FALSE(html.contains(">q<&|"));
  EXPECT_TRUE(html.contains("0x00"));
}

TEST(SpecDoc, MarkdownHasPipeTableAndEscapedCells) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "my_regs");
  ASSERT_TRUE(result.ok());
  const QString md =
      apb::SpecDocGenerator::generateMarkdown(result.design, "my_regs");
  EXPECT_TRUE(md.startsWith("# my_regs"));
  EXPECT_TRUE(md.contains("| PADDR | I2C Addr | Lane | Bits | Signal |"));
  EXPECT_TRUE(md.contains("| `0x000` | 0 | 0 | [7:0] | `regA[7:0]` | "
                          "internal (REG_regA) | X | RW | 0x00 |"));
  EXPECT_TRUE(md.contains("| `0x000` | 2 | 2 | [7:0] | `cfgA[15:8]` | "
                          "input | O | RO | 0x12 |"));
  const QString escaped =
      apb::SpecDocGenerator::generateMarkdown(escapedDesign(), "m|1");
  EXPECT_TRUE(escaped.contains("m\\|1"));
  EXPECT_TRUE(escaped.contains("q&lt;&amp;\\|"));
}

TEST(SpecDoc, RegPrefixedSignalKeepsItsWireName) {
  apb::RtlDesign d;
  d.bytes[0].used = true;
  apb::RtlBit b; b.mapped = true; b.signal = "REG_flag";
  d.bytes[0].bits[0] = b;
  apb::RtlSignal s; s.name = "REG_flag"; s.direction = "output";
  d.ports.append(s);
  const QString h = apb::SpecDocGenerator::generateHtml(d, "m");
  EXPECT_TRUE(h.contains("output (REG_flag)"));
  EXPECT_FALSE(h.contains("REG_REG_flag"));
  EXPECT_FALSE(apb::SpecDocGenerator::generateMarkdown(d, "m")
                   .contains("REG_REG_flag"));
}
