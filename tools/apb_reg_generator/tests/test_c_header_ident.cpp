#include <gtest/gtest.h>
#include <QSet>
#include "generator/CHeaderGenerator.h"
#include "generator/CHeaderInternal.h"

TEST(CHeader, MacroIdentSanitizesUnsafeNames) {
  EXPECT_EQ(apb::cheader::macroIdent("bus$0"), QString("BUS_0"));
  EXPECT_EQ(apb::cheader::macroIdent("9reg"), QString("_9REG"));
  EXPECT_EQ(apb::cheader::macroIdent("a-b.c"), QString("A_B_C"));
  EXPECT_EQ(apb::cheader::macroIdent(""), QString("_"));
}

TEST(CHeaderIdent, CollidingMacroNamesAreDisambiguated) {
  apb::RtlDesign d;
  d.bytes[0].used = true;
  apb::RtlBit a; a.mapped = true; a.signal = "cfgA";
  apb::RtlBit b; b.mapped = true; b.signal = "cfga";
  apb::RtlBit c; c.mapped = true; c.signal = "byte_000";
  d.bytes[0].bits[0] = a;
  d.bytes[0].bits[1] = b;
  d.bytes[0].bits[2] = c;
  apb::RtlSignal s1; s1.name = "cfgA"; s1.direction = "output";
  apb::RtlSignal s2; s2.name = "cfga"; s2.direction = "output";
  apb::RtlSignal s3; s3.name = "byte_000"; s3.direction = "internal";
  d.ports = {s1, s2, s3};
  const QString h = apb::CHeaderGenerator::generate(d, "m");
  QSet<QString> names;
  int dups = 0;
  for (const QString& ln : h.split('\n')) {
    if (!ln.startsWith("#define ")) { continue; }
    const QString name = ln.mid(8).section(' ', 0, 0);
    if (names.contains(name)) { ++dups; }
    names.insert(name);
  }
  EXPECT_EQ(dups, 0) << h.toStdString();
  EXPECT_TRUE(h.contains("M_CFGA_MASK"));
  EXPECT_TRUE(h.contains("M_CFGA_2_MASK"));
  EXPECT_TRUE(h.contains("M_BYTE_000_MASK"));
  EXPECT_TRUE(h.contains("M_BYTE_000_2_MASK"));
}
