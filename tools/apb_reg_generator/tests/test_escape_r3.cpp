#include <gtest/gtest.h>
#include "generator/CHeaderGenerator.h"
#include "generator/SpecDocGenerator.h"

namespace {

apb::RtlDesign designWithSignal(const QString& name) {
  apb::RtlDesign d;
  d.bytes[0].used = true;
  apb::RtlBit bit;
  bit.mapped = true;
  bit.signal = name;
  bit.sigBit = 0;
  d.bytes[0].bits[0] = bit;
  apb::RtlSignal s;
  s.name = name;
  s.direction = QStringLiteral("output");
  d.ports.append(s);
  return d;
}

bool anyDefineStartsWithUnderscore(const QString& header) {
  for (const QString& ln : header.split('\n')) {
    if (!ln.startsWith(QStringLiteral("#define "))) { continue; }
    const QString name = ln.mid(8).section(' ', 0, 0);
    if (name.startsWith(QLatin1Char('_'))) { return true; }
  }
  return false;
}

}  // namespace

TEST(EscapeR3, CHeaderCommentInjectionIsNeutralized) {
  const QString bad = QStringLiteral("m*/x\nint evil = 1;");
  const QString h =
      apb::CHeaderGenerator::generate(designWithSignal("d"), bad);
  EXPECT_TRUE(h.contains(QStringLiteral("m* /x int evil = 1;")));
  EXPECT_FALSE(h.contains(QStringLiteral("m*/x")));
  EXPECT_FALSE(h.contains(QStringLiteral("\nint evil")));
}

TEST(EscapeR3, CHeaderSignalCommentIsNeutralized) {
  const QString sig = QStringLiteral("a*/b\nc");
  const QString h =
      apb::CHeaderGenerator::generate(designWithSignal(sig), "m");
  EXPECT_TRUE(h.contains(QStringLiteral("/* a* /b c: output */")));
  EXPECT_FALSE(h.contains(QStringLiteral("a*/b")));
}

TEST(EscapeR3, CHeaderPrefixAvoidsC99ReservedUnderscore) {
  const QString h =
      apb::CHeaderGenerator::generate(designWithSignal("d"), "_top");
  EXPECT_TRUE(h.contains(QStringLiteral("#ifndef M_TOP_REGS_H")));
  EXPECT_TRUE(h.contains(QStringLiteral("M_TOP_BYTE_000_ADDR")));
  EXPECT_FALSE(anyDefineStartsWithUnderscore(h));
}

TEST(EscapeR3, SpecDocHtmlAndMarkdownNeutralizeControlAndBacktick) {
  const QString ctrl = QStringLiteral("a\x01") + QStringLiteral("b");
  const QString html =
      apb::SpecDocGenerator::generateHtml(designWithSignal(ctrl),
                                          QStringLiteral("m\x01") +
                                              QStringLiteral("x"));
  EXPECT_TRUE(html.contains(QStringLiteral("m x")));
  EXPECT_TRUE(html.contains(QStringLiteral("a b")));
  EXPECT_FALSE(html.contains(QChar(0x01)));
  const QString md = apb::SpecDocGenerator::generateMarkdown(
      designWithSignal(QStringLiteral("a`b")), QStringLiteral("m\rx"));
  EXPECT_TRUE(md.startsWith(QStringLiteral("# m x")));
  EXPECT_TRUE(md.contains(QStringLiteral("a&#96;b[0]")));
}
