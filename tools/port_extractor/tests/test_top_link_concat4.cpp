#include "top_link_util.h"
#include "top_link_concat_util.h"
#include "exporter/ExcelWriter.h"
#include "file_guard/TextFile.h"

using namespace tlink;
using tlconcat::hasConcatDiag;

TEST(TopConcat, SkipItemBlanksFollowingPortBits) {
  const fs::path dir = freshDir("vpe_concat_skipbits");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [7:0] aa);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t6 (input wire [3:0] bb, input wire [3:0] cc);\n"
      "  sub u_sub (.aa({bb,0,cc}));\n"
      "endmodule\n");
  ExtractConfig cfg;
  cfg.inputFiles = {sub};
  cfg.allowSvExtension = true;
  cfg.outputDir = pathToUtf8(dir / "out");
  cfg.topFile = top;
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
  EXPECT_EQ(r.status, "warning");
  EXPECT_TRUE(hasConcatDiag(r, "폭 없는 상수"));
  EXPECT_FALSE(hasConcatDiag(r, "비트 불일치"));
  const PortInfo* p = portOf(r, "aa");
  ASSERT_NE(p, nullptr);
  ASSERT_EQ(p->concatItems.size(), 3u);
  EXPECT_EQ(p->concatItems[0].portBits, "[7:4]");
  EXPECT_EQ(p->concatItems[1].portBits, "분해 불가");
  EXPECT_EQ(p->concatItems[1].type, "skip");
  EXPECT_EQ(p->concatItems[2].portBits, "");
  EXPECT_EQ(p->concatItems[2].netName, "cc");
  std::string err;
  ASSERT_TRUE(saveExtractOutputs(cfg, r, "20261229", err)) << err;
  bool hasSheet = false;
  ASSERT_TRUE(excelSheetExists(r.outputs.xlsx, "연접 분해", hasSheet, err));
  EXPECT_TRUE(hasSheet);
  std::vector<std::string> row;
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "연접 분해", 3, 6, row, err));
  EXPECT_EQ(row[1], "분해 불가");
  ASSERT_TRUE(readSheetRowN(r.outputs.xlsx, "연접 분해", 4, 6, row, err));
  EXPECT_EQ(row[1], "");
  fs::remove_all(dir);
}

TEST(TopConcat, ReplicatedConstAndSignalWidths) {
  const fs::path dir = freshDir("vpe_concat_repl");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [7:0] x, input wire [3:0] z,\n"
      "             input wire [1:0] y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t7 (input wire a);\n"
      "  sub u_sub (.x({8{1'b0}}), .z({2'b10,{2{a}}}), .y({2{a}}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* x = portOf(r, "x");
  ASSERT_NE(x, nullptr);
  ASSERT_EQ(x->concatItems.size(), 1u);
  EXPECT_EQ(x->concatItems[0].portBits, "[7:0]");
  EXPECT_EQ(x->concatItems[0].netName, "8'b00000000");
  EXPECT_EQ(x->concatItems[0].type, "const");
  const PortInfo* z = portOf(r, "z");
  ASSERT_NE(z, nullptr);
  ASSERT_EQ(z->concatItems.size(), 2u);
  EXPECT_EQ(z->concatItems[0].portBits, "[3:2]");
  EXPECT_EQ(z->concatItems[0].netName, "2'b10");
  EXPECT_EQ(z->concatItems[1].portBits, "[1:0]");
  EXPECT_EQ(z->concatItems[1].netName, "a");
  const PortInfo* y = portOf(r, "y");
  ASSERT_NE(y, nullptr);
  ASSERT_EQ(y->concatItems.size(), 1u);
  EXPECT_EQ(y->concatItems[0].portBits, "[1:0]");
  EXPECT_EQ(y->concatItems[0].netBits, "[0]");
  fs::remove_all(dir);
}
