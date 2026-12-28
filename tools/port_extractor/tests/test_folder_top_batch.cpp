#include "top_link_util.h"
#include "pipeline/FolderTop.h"
#include "pipeline/FolderBatch.h"
#include "exporter/ExcelWriter.h"

using namespace tlink;

namespace ftbatch {
inline const char* kTop =
    "module top (input wire clk_sys, output wire [7:0] dout);\n"
    "  wire [7:0] mid;\n"
    "  wire busy;\n"
    "  dma_mod u_dma (.clk(clk_sys), .data(mid), .busy(busy));\n"
    "  ch_mod u_ch0 (.clk(clk_sys), .din(mid), .dout(dout));\n"
    "  ch_mod u_ch1 (.clk(clk_sys), .din(mid), .dout());\n"
    "endmodule\n";
inline const char* kDma =
    "module dma_mod (input wire clk, output wire [7:0] data,\n"
    "  output wire busy);\nendmodule\n";
inline const char* kCh =
    "module ch_mod (input wire clk, input wire [7:0] din,\n"
    "  output wire [7:0] dout);\nendmodule\n";
inline const char* kOrphan =
    "module orphan_mod (input wire a, output wire y);\nendmodule\n";
}  // namespace ftbatch

TEST(FolderTopBatch, ExtractsEachTopInstanceAndUnmatchedFile) {
  const fs::path dir = freshDir("vpe_foldertop_batch");
  const std::string top = writeFile(dir / "top.v", ftbatch::kTop);
  const std::string dma = writeFile(dir / "dma.v", ftbatch::kDma);
  const std::string ch = writeFile(dir / "ch.v", ftbatch::kCh);
  const std::string orphan = writeFile(dir / "orphan.v", ftbatch::kOrphan);
  const fs::path out = dir / "out";
  ExtractConfig base;
  base.allowSvExtension = true;
  base.outputDir = pathToUtf8(out);
  FolderTopPlan plan = analyzeFolderTop({top, dma, ch, orphan}, {}, base,
      (dir / "tmp").string(), "");
  ASSERT_TRUE(plan.ok) << plan.error;
  BatchTopOptions opts;
  opts.topFile = plan.topFile;
  opts.topModule = plan.topModule;
  opts.instances = plan.instances;
  SlangFrontend fe;
  BatchResult res = extractBatchWithTop({top, dma, ch, orphan}, base, opts,
      fe, (dir / "tmp").string(), "S1");
  ASSERT_TRUE(res.ok) << res.error;
  EXPECT_EQ(res.failed, 0);
  EXPECT_EQ(res.success, 4);
  EXPECT_TRUE(fs::exists(out / "u_dma.xlsx"));
  EXPECT_TRUE(fs::exists(out / "u_ch0.xlsx"));
  EXPECT_TRUE(fs::exists(out / "u_ch1.xlsx"));
  EXPECT_TRUE(fs::exists(out / "orphan_ports.xlsx"));
  EXPECT_FALSE(fs::exists(out / "top.xlsx"));
  EXPECT_FALSE(fs::exists(out / "top_ports.xlsx"));
  std::vector<std::string> row;
  std::string err;
  // u_ch0: clk(2행), din(3행), dout → din은 mid wire, 상대 u_dma·u_ch1.
  ASSERT_TRUE(readPortsSheetRow(pathToUtf8(out / "u_ch0.xlsx"), "Ports", 3,
                                row, err)) << err;
  EXPECT_EQ(row[2], "din");
  EXPECT_EQ(row[3], "mid");
  EXPECT_EQ(row[4], "wire");
  EXPECT_EQ(row[5], "u_dma, u_ch1");
  // u_dma: data(3행)는 mid, busy(4행)는 미연결.
  ASSERT_TRUE(readPortsSheetRow(pathToUtf8(out / "u_dma.xlsx"), "Ports", 3,
                                row, err)) << err;
  EXPECT_EQ(row[2], "data");
  EXPECT_EQ(row[5], "u_ch0, u_ch1");
  ASSERT_TRUE(readPortsSheetRow(pathToUtf8(out / "u_dma.xlsx"), "Ports", 4,
                                row, err)) << err;
  EXPECT_EQ(row[5], "미연결");
  // orphan_ports.xlsx: Top 미매칭 파일은 기본 추출(빈 Top 열).
  ASSERT_TRUE(readPortsSheetRow(pathToUtf8(out / "orphan_ports.xlsx"), "Ports",
                                2, row, err)) << err;
  EXPECT_EQ(row[2], "a");
  EXPECT_EQ(row[3], "");
  EXPECT_EQ(row[5], "");
  fs::remove_all(dir);
}
