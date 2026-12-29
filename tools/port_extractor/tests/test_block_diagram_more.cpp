#include <gtest/gtest.h>
#include <chrono>
#include <string>
#include "exporter/BlockDiagram.h"
#include "top_link_util.h"
#include "pipeline/FolderTop.h"

using namespace vpe;
namespace fs = std::filesystem;

TEST(BlockDiagram, LargePortCountFastAndValid) {
  ModuleInfo m;
  m.name = "huge_mod";
  for (int i = 0; i < 120; ++i) {
    PortInfo in;
    in.name = "in_" + std::to_string(i);
    in.direction = "input";
    in.bitDepth = 1;
    in.widthKnown = true;
    m.ports.push_back(in);
    PortInfo out;
    out.name = "out_" + std::to_string(i);
    out.direction = "output";
    out.bitDepth = 8;
    out.widthKnown = true;
    m.ports.push_back(out);
  }
  for (int i = 0; i < 10; ++i) {
    PortInfo io;
    io.name = "io_" + std::to_string(i);
    io.direction = "inout";
    io.widthKnown = true;
    m.ports.push_back(io);
  }
  const auto t0 = std::chrono::steady_clock::now();
  const std::string svg = buildBlockDiagramSvg(m, "u_huge");
  const double ms = std::chrono::duration<double, std::milli>(
      std::chrono::steady_clock::now() - t0).count();
  EXPECT_LT(ms, 10.0);
  EXPECT_TRUE(svg.find(">u_huge<") != std::string::npos);
  EXPECT_TRUE(svg.find(">huge_mod<") != std::string::npos);
  EXPECT_TRUE(svg.find("in_0") != std::string::npos);
  EXPECT_TRUE(svg.find("out_119") != std::string::npos);
  EXPECT_TRUE(svg.find("io_9") != std::string::npos);
  EXPECT_TRUE(svg.find("</svg>") != std::string::npos);
  EXPECT_EQ(svg.find("nan"), std::string::npos);
  EXPECT_EQ(svg.find("inf"), std::string::npos);
}

TEST(BlockDiagram, FolderScanBuildsModulePortsOnce) {
  const fs::path dir = tlink::freshDir("vpe_block_folder_ports");
  const std::string top = tlink::writeFile(dir / "top.v",
      "module top (input wire clk_sys, output wire [7:0] dout);\n"
      "  wire [7:0] mid;\n"
      "  dma_mod u_dma (.clk(clk_sys), .data(mid));\n"
      "  ch_mod u_ch0 (.clk(clk_sys), .din(mid), .dout(dout));\n"
      "endmodule\n");
  const std::string dma = tlink::writeFile(dir / "dma.v",
      "module dma_mod (input wire clk, output wire [7:0] data);\n"
      "endmodule\n");
  const std::string ch = tlink::writeFile(dir / "ch.v",
      "module ch_mod (input wire clk, input wire [7:0] din,\n"
      "  output wire [7:0] dout);\nendmodule\n");
  ExtractConfig cfg;
  cfg.allowSvExtension = true;
  FolderTopPlan plan = analyzeFolderTop({top, dma, ch}, {}, cfg,
                                        (dir / "tmp").string(), "");
  ASSERT_TRUE(plan.ok) << plan.error;
  const FolderModulePorts* dm = nullptr;
  const FolderModulePorts* tp = nullptr;
  for (const FolderModulePorts& mp : plan.modulePorts) {
    if (mp.moduleName == "dma_mod") { dm = &mp; }
    if (mp.moduleName == "top") { tp = &mp; }
  }
  ASSERT_NE(dm, nullptr);
  ASSERT_NE(tp, nullptr);
  EXPECT_EQ(dm->file, dma);
  EXPECT_EQ(dm->ports.size(), 2u);
  EXPECT_EQ(dm->ports[0].name, "clk");
  EXPECT_EQ(dm->ports[0].direction, "input");
  EXPECT_EQ(dm->ports[1].name, "data");
  EXPECT_TRUE(dm->ports[1].widthKnown);
  EXPECT_EQ(dm->ports[1].bitDepth, 8);
  EXPECT_TRUE(tp->topLevel);
  EXPECT_EQ(tp->ports.size(), 2u);
  EXPECT_TRUE(plan.topModule == "top");
  fs::remove_all(dir);
}
