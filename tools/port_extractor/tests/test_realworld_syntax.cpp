#include "realworld_util.h"

using namespace rw;

TEST(RealWorld, NonAnsiDirectivesIfdefAndMultiModule) {
  const fs::path dir = freshDir("vpe_rw_syntax");
  const std::string top = writeFile(dir / "top.v",
      "`timescale 1ns/1ps\n`default_nettype none\n"
      "module top (\n  input clk,\n`ifdef WIDE\n"
      "  input [15:0] data,\n`else\n  input [7:0] data,\n`endif\n"
      "  output [7:0] q\n);\n  sub u0 (.d(data), .q(q));\nendmodule\n"
      "module sub (d, q);\n  input [7:0] d;\n  output [7:0] q;\n"
      "  assign q = d;\nendmodule\n`default_nettype wire\n");
  ExtractConfig cfg;
  cfg.inputFiles = {top};
  cfg.defines["WIDE"] = "1";
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
  EXPECT_NE(r.status, "error");
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].name, "top");
  EXPECT_EQ(widthOf(r, "data"), 16);
  EXPECT_EQ(widthOf(r, "q"), 8);
  fs::remove_all(dir);
}

TEST(RealWorld, BomAndCp949KoreanComments) {
  const fs::path dir = freshDir("vpe_rw_enc");
  const std::string bom = "\xEF\xBB\xBFmodule bom_top (\n"
      "  input [3:0] a, // 한글 주석\n  output y\n);\nendmodule\n";
  ExtractResult r1 = runOne(writeFile(dir / "bom.v", bom), dir / "tmp");
  ASSERT_EQ(r1.status, "ok");
  EXPECT_EQ(widthOf(r1, "a"), 4);
  std::string cp = "// ";
  cp.push_back(static_cast<char>(0xC7));
  cp.push_back(static_cast<char>(0xE1));
  cp += "\nmodule cp_top (input [5:0] b, output z);\nendmodule\n";
  ExtractResult r2 = runOne(writeFile(dir / "cp.v", cp), dir / "tmp");
  ASSERT_EQ(r2.status, "ok");
  EXPECT_EQ(widthOf(r2, "b"), 6);
  fs::remove_all(dir);
}

TEST(RealWorld, SyntaxErrorReportsLineColumnSnippet) {
  const fs::path dir = freshDir("vpe_rw_syn");
  const std::string bad = writeFile(dir / "bad.v",
      "module bad (\n  input a,\n  output y;\nendmodule\n");
  ExtractResult r = runOne(bad, dir / "tmp");
  EXPECT_EQ(r.status, "error");
  bool found = false;
  for (const Diagnostic& d : r.diagnostics) {
    if (d.severity != Severity::Error) { continue; }
    EXPECT_GT(d.line, 0);
    EXPECT_FALSE(d.snippet.empty());
    EXPECT_FALSE(d.fixHint.empty());
    found = true;
  }
  EXPECT_TRUE(found);
  fs::remove_all(dir);
}
