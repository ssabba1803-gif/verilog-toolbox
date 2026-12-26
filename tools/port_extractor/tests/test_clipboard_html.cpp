#include <gtest/gtest.h>
#include "exporter/ClipboardEncoder.h"
#include "exporter/FormulaGuard.h"

using namespace vpe;

TEST(ClipboardHtml, TableHasHeaderStylesAndEscaping) {
  ModuleInfo m;
  m.name = "top";
  PortInfo p1;
  p1.direction = "input";
  p1.name = "clk";
  p1.bitDepth = 1;
  p1.widthKnown = true;
  PortInfo p2;
  p2.direction = "output";
  p2.name = "y<z>&\"q\"";
  p2.bitDepth = 8;
  p2.widthKnown = true;
  PortInfo p3;
  p3.direction = "input";
  p3.name = "=cmd";
  p3.widthKnown = false;
  m.ports = {p1, p2, p3};
  std::string html = encodeHtmlTable(m, {}, true);
  EXPECT_NE(html.find("<table"), std::string::npos);
  EXPECT_NE(html.find("border-collapse:collapse"), std::string::npos);
  EXPECT_NE(html.find("font-weight:bold"), std::string::npos);
  EXPECT_NE(html.find("background-color:#E8E8E8"), std::string::npos);
  EXPECT_NE(html.find(">Direction<"), std::string::npos);
  EXPECT_NE(html.find(">Bit Depth<"), std::string::npos);
  EXPECT_NE(html.find(">Signal Name<"), std::string::npos);
  EXPECT_EQ(html.find(">Top Net Name<"), std::string::npos);
  EXPECT_EQ(html.find(">Top Type<"), std::string::npos);
  EXPECT_NE(html.find(">clk<"), std::string::npos);
  EXPECT_EQ(html.find("Description"), std::string::npos);
  EXPECT_NE(html.find("y&lt;z&gt;&amp;&quot;q&quot;"), std::string::npos);
  EXPECT_NE(html.find("&#39;=cmd"), std::string::npos);
  EXPECT_NE(html.find("text-align:right"), std::string::npos);
  std::string partial = encodeHtmlTable(m, {1}, false);
  EXPECT_EQ(partial.find("Direction"), std::string::npos);
  EXPECT_NE(partial.find(">y&lt;z&gt;"), std::string::npos);
  EXPECT_EQ(partial.find("clk"), std::string::npos);
}

TEST(FormulaGuard, SkipsTabsNewlinesAndControlChars) {
  EXPECT_EQ(guardFormula("\t=cmd"), "\t'=cmd");
  EXPECT_EQ(guardFormula("\r-1"), "\r'-1");
  EXPECT_EQ(guardFormula("\x01@x"), "\x01'@x");
  EXPECT_EQ(guardFormula("\n+cmd"), "\n'+cmd");
  EXPECT_EQ(guardFormula("\x7f=cmd"), "\x7f'=cmd");
}

TEST(ClipboardHtml, ControlCharsBecomeSpacesAndFormulaIsGuarded) {
  ModuleInfo m;
  m.name = "top";
  PortInfo p1;
  p1.direction = "input";
  p1.name = "\t=evil";
  p1.bitDepth = 8;
  p1.widthKnown = true;
  PortInfo p2;
  p2.direction = "input";
  p2.name = "a\x01" "b\x7f" "c";
  p2.bitDepth = 8;
  p2.widthKnown = true;
  m.ports = {p1, p2};
  const std::string html = encodeHtmlTable(m, {}, true);
  EXPECT_NE(html.find("&#39;=evil"), std::string::npos);
  EXPECT_EQ(html.find('\x01'), std::string::npos);
  EXPECT_EQ(html.find('\x7f'), std::string::npos);
  EXPECT_NE(html.find("a b c"), std::string::npos);
  const std::string tsv = encodePortsTsv(m, {}, true);
  EXPECT_NE(tsv.find(" '=evil"), std::string::npos);
  EXPECT_EQ(tsv.find('\x01'), std::string::npos);
  EXPECT_NE(tsv.find("a b c"), std::string::npos);
}
