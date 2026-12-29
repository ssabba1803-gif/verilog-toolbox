#include <gtest/gtest.h>
#include <string>
#include "exporter/BlockDiagram.h"

using namespace vpe;

namespace {
PortInfo port(const std::string& name, const std::string& dir,
              int width = 1) {
  PortInfo p;
  p.moduleName = "isp_core";
  p.name = name; p.direction = dir;
  p.bitDepth = width; p.widthKnown = true;
  return p;
}
PortInfo linked(const std::string& name, const std::string& dir,
                const std::string& net, const std::string& type,
                const std::string& to = "") {
  PortInfo p = port(name, dir);
  p.topNetName = net; p.topType = type; p.connectedTo = to;
  return p;
}
ModuleInfo demoModule() {
  ModuleInfo m;
  m.name = "isp_core";
  m.ports = {linked("clk", "input", "sys_clk", "wire", "u_clk_gen"),
             linked("rst_n", "input", "sys_rst_n", "input"),
             port("data_in", "input", 8),
             linked("resp_ready", "output", "dma_resp_rdy", "wire", "u_dma"),
             linked("irq_done", "output", "isp_irq_done", "output"),
             linked("i2c_sda", "inout", "pad_i2c_sda", "inout")};
  return m;
}
bool has(const std::string& s, const std::string& needle) {
  return s.find(needle) != std::string::npos;
}
}  // namespace

TEST(BlockDiagram, SingleModule4x3Palette) {
  ModuleInfo m;
  m.name = "isp_core";
  m.ports = {port("clk", "input"), port("data_in", "input", 8),
             port("resp_ready", "output"), port("i2c_sda", "inout")};
  const std::string svg = buildBlockDiagramSvg(m);
  EXPECT_TRUE(has(svg, "viewBox=\"0 0 720 540\""));
  EXPECT_TRUE(has(svg, "width=\"720\" height=\"540\""));
  EXPECT_TRUE(has(svg, "fill=\"#FFFFFF\""));
  EXPECT_TRUE(has(svg, "isp_core"));
  EXPECT_FALSE(has(svg, "inst: "));
  EXPECT_FALSE(has(svg, ">in "));
  EXPECT_FALSE(has(svg, "height=\"64\""));
  EXPECT_TRUE(has(svg, "data_in[7:0]"));
  EXPECT_FALSE(has(svg, "#8B5CF6"));
  EXPECT_TRUE(has(svg, "#0284C7"));
  EXPECT_TRUE(has(svg, "#059669"));
  EXPECT_TRUE(has(svg, "#64748B"));
  EXPECT_TRUE(has(svg, "stroke-width=\"3.4\""));
  EXPECT_TRUE(has(svg, ">[7:0]<"));
  EXPECT_FALSE(has(svg, "Top In"));
  EXPECT_EQ(svg.find("nan"), std::string::npos);
  EXPECT_EQ(svg.find("inf"), std::string::npos);
}
TEST(BlockDiagram, TopLinkedNetsPillsAndInstance) {
  const std::string svg = buildBlockDiagramSvg(demoModule(), "u_isp_core");
  EXPECT_TRUE(has(svg, ">u_isp_core<"));
  EXPECT_TRUE(has(svg, ">isp_core<"));
  EXPECT_FALSE(has(svg, "inst: u_isp_core"));
  EXPECT_FALSE(has(svg, ">in 3 "));
  for (const char* s : {"sys_clk", "sys_rst_n", "u_clk_gen", "u_dma",
                        "Top In", "Top Out", "Top Inout", "dma_resp_rdy",
                        "pad_i2c_sda", "data_in[7:0]"}) {
    EXPECT_TRUE(has(svg, s)) << s;
  }
}
TEST(BlockDiagram, EmptyPortsStillValid) {
  ModuleInfo m;
  m.name = "empty_mod";
  const std::string svg = buildBlockDiagramSvg(m);
  EXPECT_TRUE(has(svg, "No ports"));
  EXPECT_TRUE(has(svg, "</svg>"));
  EXPECT_TRUE(has(svg, ">empty_mod<"));
  EXPECT_FALSE(has(svg, ">in 0 "));
}
TEST(BlockDiagram, EscapesXmlSpecialChars) {
  ModuleInfo m;
  m.name = "a&b<c>";
  PortInfo p = linked("x\"y", "input", "n'&1", "wire", "u<0>");
  m.ports = {p};
  const std::string svg = buildBlockDiagramSvg(m);
  EXPECT_TRUE(has(svg, "a&amp;b&lt;c&gt;"));
  EXPECT_TRUE(has(svg, "x&quot;y"));
  EXPECT_TRUE(has(svg, "n&apos;&amp;1"));
  EXPECT_TRUE(has(svg, "u&lt;0&gt;"));
}
