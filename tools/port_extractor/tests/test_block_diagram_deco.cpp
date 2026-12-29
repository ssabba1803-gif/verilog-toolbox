#include <gtest/gtest.h>
#include <string>
#include "exporter/BlockDiagram.h"

using namespace vpe;

namespace {
PortInfo mkPort(const std::string& name, const std::string& dir, int width) {
  PortInfo p;
  p.moduleName = "demo";
  p.name = name;
  p.direction = dir;
  p.bitDepth = width;
  p.widthKnown = true;
  return p;
}
bool has(const std::string& s, const std::string& needle) {
  return s.find(needle) != std::string::npos;
}
int countOf(const std::string& s, const std::string& needle) {
  int n = 0;
  size_t pos = 0;
  while ((pos = s.find(needle, pos)) != std::string::npos) {
    ++n;
    pos += needle.size();
  }
  return n;
}
ModuleInfo demo() {
  ModuleInfo m;
  m.name = "demo";
  PortInfo en = mkPort("en", "input", 1);
  en.checkNote = "점검해 보세요: assign L12 (en = regb[4])";
  m.ports = {mkPort("clk", "input", 1), en,
             mkPort("dout", "output", 8)};
  return m;
}
}  // namespace

TEST(BlockDiagramDeco, WarningBadgesOnlyInPreview) {
  const ModuleInfo m = demo();
  const std::string clean = buildBlockDiagramSvg(m);
  EXPECT_FALSE(has(clean, "#D97706"));
  BlockDiagramOptions opt;
  opt.showWarnings = true;
  const std::string prev = buildBlockDiagramSvg(m, "", opt);
  EXPECT_EQ(countOf(prev, "fill=\"#D97706\""), 1);
  EXPECT_TRUE(has(prev, "stroke=\"#D97706\""));
  EXPECT_TRUE(has(prev, "fill=\"none\""));
  EXPECT_FALSE(has(prev, ">!<"));
}

TEST(BlockDiagramDeco, ActivePortHighlightIsSelectionPurple) {
  const ModuleInfo m = demo();
  BlockDiagramOptions opt;
  opt.activePort = 2;
  opt.showWarnings = true;
  const std::string svg = buildBlockDiagramSvg(m, "", opt);
  EXPECT_TRUE(has(svg, "#7C3AED"));
  EXPECT_TRUE(has(svg, "#DDD6FE"));
  EXPECT_TRUE(has(svg, "stroke=\"#7C3AED\" stroke-width=\"4.6\""));
  const std::string base = buildBlockDiagramSvg(m);
  EXPECT_FALSE(has(base, "#7C3AED"));
  EXPECT_FALSE(has(base, "#DDD6FE"));
}

TEST(BlockDiagramDeco, OutOfRangeActivePortIsIgnored) {
  const ModuleInfo m = demo();
  BlockDiagramOptions opt;
  opt.activePort = 99;
  const std::string svg = buildBlockDiagramSvg(m, "", opt);
  EXPECT_FALSE(has(svg, "#7C3AED"));
  EXPECT_TRUE(has(svg, "</svg>"));
}

TEST(BlockDiagramDeco, BusWireThickerThanSingleBit) {
  ModuleInfo m;
  m.name = "bus_demo";
  m.ports = {mkPort("bit_sig", "input", 1), mkPort("bus_sig", "input", 16),
             mkPort("io_bus", "inout", 8)};
  const std::string svg = buildBlockDiagramSvg(m);
  EXPECT_EQ(countOf(svg, "stroke-width=\"1.8\""), 1);
  EXPECT_EQ(countOf(svg, "stroke-width=\"3.4\""), 2);
  EXPECT_TRUE(has(svg, ">[15:0]<"));
  EXPECT_TRUE(has(svg, ">[7:0]<"));
}
