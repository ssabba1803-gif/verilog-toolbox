#include "top_link_util.h"
#include "top_link_concat_util.h"

using namespace tlink;
using tlconcat::hasConcatDiag;

TEST(TopConcat, ExplicitBitSlicesFromMsb) {
  const fs::path dir = freshDir("vpe_concat_explicit");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [23:0] rgb);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t1 (input wire [7:0] r, input wire [7:0] g,\n"
      "           input wire [7:0] b);\n"
      "  sub u_sub (.rgb({r[7:0],g[7:0],b[7:0]}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "rgb");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->topType, "concat");
  EXPECT_EQ(p->topNetName, "{r[7:0],g[7:0],b[7:0]}");
  ASSERT_EQ(p->concatItems.size(), 3u);
  EXPECT_EQ(p->concatItems[0].portBits, "[23:16]");
  EXPECT_EQ(p->concatItems[0].netName, "r");
  EXPECT_EQ(p->concatItems[0].netBits, "[7:0]");
  EXPECT_EQ(p->concatItems[0].bitSource, "명시");
  EXPECT_EQ(p->concatItems[0].type, "wire");
  EXPECT_EQ(p->concatItems[2].portBits, "[7:0]");
  fs::remove_all(dir);
}


TEST(TopConcat, UnslicedParamNonAnsiAndNonZeroRange) {
  const fs::path dir = freshDir("vpe_concat_decl");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [19:0] aa);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t2 (aa);\n"
      "  parameter WIDTH = 8;\n"
      "  input [19:0] aa;\n"
      "  wire [WIDTH-1:0] bb;\n"
      "  reg [3:0] cc;\n"
      "  wire [8:1] dd;\n"
      "  sub u_sub (.aa({bb,cc,dd}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "aa");
  ASSERT_NE(p, nullptr);
  ASSERT_EQ(p->concatItems.size(), 3u);
  EXPECT_EQ(p->concatItems[0].portBits, "[19:12]");
  EXPECT_EQ(p->concatItems[0].netBits, "[7:0]");
  EXPECT_EQ(p->concatItems[0].bitSource, "선언");
  EXPECT_EQ(p->concatItems[0].type, "wire");
  EXPECT_EQ(p->concatItems[1].portBits, "[11:8]");
  EXPECT_EQ(p->concatItems[1].netBits, "[3:0]");
  EXPECT_EQ(p->concatItems[1].type, "reg");
  EXPECT_EQ(p->concatItems[2].portBits, "[7:0]");
  EXPECT_EQ(p->concatItems[2].netBits, "[8:1]");
  fs::remove_all(dir);
}

