#include "top_link_util.h"
#include "top_link_fixture.h"
#include "exporter/ExcelWriter.h"
#include "file_guard/TextFile.h"

using namespace tlink;

TEST(TopConcat, ExcelSheetCheckColumnAndReport) {
  const fs::path dir = freshDir("vpe_concat_export");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire [15:0] aa, input wire en,\n"
      "             output wire [7:0] y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module regbank (input wire clk, output wire [7:0] q);\nendmodule\n"
      "module tb (input wire clk, output wire [7:0] y_out);\n"
      "  wire [7:0] bb;\n  wire [3:0] cc;\n  wire [3:0] dd;\n"
      "  wire [7:0] regb;\n  wire en_test;\n"
      "  regbank u_regbank (.clk(clk), .q(regb));\n"
      "  assign en_test = regb[4];\n"
      "  leaf u_dma (.aa({bb,cc,dd}), .en(en_test), .y(y_out));\n"
      "endmodule\n");
  ExtractConfig cfg;
  cfg.inputFiles = {sub};
  cfg.allowSvExtension = true;
  cfg.outputDir = pathToUtf8(dir / "out");
  cfg.topFile = top;
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  std::string err;
  ASSERT_TRUE(saveExtractOutputs(cfg, r, "20261228", err)) << err;
  bool hasSheet = false;
  ASSERT_TRUE(excelSheetExists(r.outputs.xlsx, "연접 분해", hasSheet, err))
      << err;
  EXPECT_TRUE(hasSheet);
  std::vector<std::string> hdr, row;
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "Ports", 1, 7, hdr, err));
  EXPECT_EQ(hdr[6], "점검");
  bool foundNote = false;
  for (unsigned int n = 2; n <= 4; ++n) {
    ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "Ports", n, 7, row, err));
    if (row[6].find("점검해 보세요: assign L") != std::string::npos) {
      foundNote = true;
    }
  }
  EXPECT_TRUE(foundNote);
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "연접 분해", 1, 6, hdr, err));
  EXPECT_EQ(hdr[0], "Port");
  EXPECT_EQ(hdr[5], "Type");
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "연접 분해", 2, 6, row, err));
  EXPECT_EQ(row[0], "aa");
  EXPECT_EQ(row[1], "[15:8]");
  EXPECT_EQ(row[2], "bb");
  EXPECT_EQ(row[3], "[7:0]");
  EXPECT_EQ(row[4], "선언");
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "연접 분해", 4, 6, row, err));
  EXPECT_EQ(row[1], "[3:0]");
  EXPECT_EQ(row[2], "dd");
  std::string txt;
  ASSERT_TRUE(readAllBytes(r.outputs.report, txt));
  EXPECT_NE(txt.find("Top 로직 점검"), std::string::npos);
  EXPECT_NE(txt.find("연접 분해: leaf/aa"), std::string::npos);
  fs::remove_all(dir);
}

TEST(TopConcat, NoSheetWhenNoConcatRow) {
  const fs::path dir = freshDir("vpe_concat_nosheet");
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
  std::string err;
  ASSERT_TRUE(saveExtractOutputs(cfg, r, "20261228", err)) << err;
  bool hasSheet = true;
  ASSERT_TRUE(excelSheetExists(r.outputs.xlsx, "연접 분해", hasSheet, err));
  EXPECT_FALSE(hasSheet);
  std::vector<std::string> hdr;
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "Ports", 1, 6, hdr, err));
  EXPECT_EQ(hdr[5], "Connected To");
  fs::remove_all(dir);
}
