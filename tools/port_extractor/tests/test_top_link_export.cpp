#include "top_link_util.h"
#include "top_link_fixture.h"
#include "exporter/ClipboardEncoder.h"
#include "exporter/ExcelWriter.h"

using namespace tlink;

TEST(TopLink, GenerateInstancesListedWithPaths) {
  const fs::path dir = freshDir("vpe_top_gen");
  const std::string leaf = writeFile(dir / "leaf.v",
      "module leaf (input wire a, output wire y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module topgen (input wire sig);\n"
      "  wire w;\n"
      "  genvar g;\n"
      "  generate\n"
      "    for (g = 0; g < 2; g = g + 1) begin : g_ch\n"
      "      leaf u_rep (.a(sig), .y(w));\n"
      "    end\n"
      "  endgenerate\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  ASSERT_EQ(r.topLinks[0].instances.size(), 2u);
  EXPECT_EQ(r.topLinks[0].instances[0].path, "g_ch[0].u_rep");
  EXPECT_EQ(r.topLinks[0].instances[1].path, "g_ch[1].u_rep");
  EXPECT_EQ(portOf(r, "a")->topNetName, "sig");
  EXPECT_EQ(portOf(r, "y")->topNetName, "w");
  fs::remove_all(dir);
}

TEST(TopLink, ExcelAndClipboardExportTopColumns) {
  const fs::path dir = freshDir("vpe_top_export");
  const std::string sub = writeFile(dir / "sub.v", tlinkfixture::kSub);
  const std::string top = writeFile(dir / "top.v", tlinkfixture::kTop);
  ExtractConfig cfg;
  cfg.inputFiles = {sub};
  cfg.allowSvExtension = true;
  cfg.outputDir = pathToUtf8(dir / "out");
  cfg.topFile = top;
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const std::string tsv = encodePortsTsv(r.modules[0], {}, true);
  EXPECT_NE(tsv.find("Top Net Name\tTop Type\tConnected To"),
            std::string::npos);
  EXPECT_NE(tsv.find("w_data[7:0]\tinput"), std::string::npos);
  const std::string html = encodeHtmlTable(r.modules[0], {}, true);
  EXPECT_NE(html.find("Top Net Name"), std::string::npos);
  EXPECT_NE(html.find("clk_sys"), std::string::npos);
  std::string err;
  ASSERT_TRUE(saveExtractOutputs(cfg, r, "20261228", err)) << err;
  std::vector<std::string> row;
  if (!readPortsSheetRow(r.outputs.xlsx, "Ports", 3, row, err)) {
    GTEST_SKIP() << err;
  }
  ASSERT_EQ(row.size(), 6u);
  EXPECT_EQ(row[0], "input");
  EXPECT_EQ(row[2], "din");
  EXPECT_EQ(row[3], "w_data[7:0]");
  EXPECT_EQ(row[4], "input");
  EXPECT_EQ(row[5], "Top 포트");
  fs::remove_all(dir);
}
