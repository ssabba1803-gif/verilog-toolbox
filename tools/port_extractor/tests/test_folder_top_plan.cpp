#include "top_link_util.h"
#include "pipeline/FolderTop.h"

using namespace tlink;

namespace foldertopfixture {
inline const char* kTop =
    "module top (input wire clk_sys, output wire [7:0] dout);\n"
    "  wire [7:0] mid;\n"
    "  dma_mod u_dma (.clk(clk_sys), .data(mid));\n"
    "  ch_mod u_ch0 (.clk(clk_sys), .din(mid), .dout(dout));\n"
    "  ch_mod u_ch1 (.clk(clk_sys), .din(mid), .dout());\n"
    "endmodule\n";
inline const char* kDma =
    "module dma_mod (input wire clk, output wire [7:0] data);\n"
    "endmodule\n";
inline const char* kCh =
    "module ch_mod (input wire clk, input wire [7:0] din,\n"
    "  output wire [7:0] dout);\nendmodule\n";
inline const char* kOrphan =
    "module orphan_mod (input wire a, output wire y);\nendmodule\n";
}  // namespace foldertopfixture

TEST(FolderTopPlan, DetectsTopCandidatesAndChildInstances) {
  const fs::path dir = freshDir("vpe_foldertop_plan");
  const std::string top = writeFile(dir / "top.v", foldertopfixture::kTop);
  const std::string dma = writeFile(dir / "dma.v", foldertopfixture::kDma);
  const std::string ch = writeFile(dir / "ch.v", foldertopfixture::kCh);
  const std::string orphan =
      writeFile(dir / "orphan.v", foldertopfixture::kOrphan);
  const std::vector<std::string> files = {top, dma, ch, orphan};
  ExtractConfig cfg;
  cfg.allowSvExtension = true;
  FolderTopPlan plan =
      analyzeFolderTop(files, {}, cfg, (dir / "tmp").string(), "");
  ASSERT_TRUE(plan.ok) << plan.error;
  EXPECT_EQ(plan.topModule, "top");
  EXPECT_EQ(plan.topFile, top);
  ASSERT_EQ(plan.candidates.size(), 2u);
  EXPECT_EQ(plan.candidates[0].moduleName, "top");
  EXPECT_EQ(plan.candidates[0].childCount, 3);
  EXPECT_EQ(plan.candidates[1].moduleName, "orphan_mod");
  ASSERT_EQ(plan.instances.size(), 3u);
  EXPECT_EQ(plan.instances[0].moduleName, "dma_mod");
  EXPECT_EQ(plan.instances[0].instancePath, "u_dma");
  EXPECT_EQ(plan.instances[0].sourceFile, dma);
  EXPECT_EQ(plan.instances[1].moduleName, "ch_mod");
  EXPECT_EQ(plan.instances[1].instancePath, "u_ch0");
  EXPECT_EQ(plan.instances[1].sourceFile, ch);
  EXPECT_EQ(plan.instances[2].instancePath, "u_ch1");
  EXPECT_EQ(plan.moduleFile.at("top"), top);
  // 명시한 Top이 없으면 미사용으로 남는다.
  FolderTopPlan none =
      analyzeFolderTop(files, {}, cfg, (dir / "tmp").string(), "__none__");
  ASSERT_TRUE(none.ok) << none.error;
  EXPECT_TRUE(none.topModule.empty());
  EXPECT_TRUE(none.instances.empty());
  fs::remove_all(dir);
}
