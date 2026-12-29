#include "top_link_util.h"
#include "top_link_concat_util.h"

using namespace tlink;
using tlconcat::hasConcatDiag;

TEST(TopConcat, UndeclaredSignalWarnsButKeepsRows) {
  const fs::path dir = freshDir("vpe_concat_undecl");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [4:0] x);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t3 (input wire [3:0] bb);\n"
      "  sub u_sub (.x({bb,dd}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  EXPECT_TRUE(hasConcatDiag(r, "신호 dd의 선언을 Top에서 찾을 수 없음"));
  const PortInfo* p = portOf(r, "x");
  ASSERT_NE(p, nullptr);
  ASSERT_EQ(p->concatItems.size(), 2u);
  EXPECT_EQ(p->concatItems[0].portBits, "[4:1]");
  EXPECT_EQ(p->concatItems[1].netName, "dd");
  // 선언 없는 신호는 폭을 확정하지 않아 비트 배정·생성이 막힌다.
  EXPECT_EQ(p->concatItems[1].portBits, "분해 불가");
  EXPECT_EQ(p->concatItems[1].netBits, "");
  EXPECT_FALSE(hasConcatDiag(r, "비트 불일치"));
  fs::remove_all(dir);
}


TEST(TopConcat, OutputConstItemAndReversedDirection) {
  const fs::path dir = freshDir("vpe_concat_out");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [3:0] i, output wire [1:0] o);\n"
      "endmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t4 (input wire a, output wire y1, output wire y0);\n"
      "  sub u_sub (.i({a,3'b0}), .o({y1,y0}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "i");
  ASSERT_NE(p, nullptr);
  ASSERT_EQ(p->concatItems.size(), 2u);
  EXPECT_EQ(p->concatItems[0].portBits, "[3]");
  EXPECT_EQ(p->concatItems[1].portBits, "[2:0]");
  EXPECT_EQ(p->concatItems[1].netName, "3'b0");
  EXPECT_EQ(p->concatItems[1].type, "const");
  EXPECT_EQ(p->concatItems[1].bitSource, "상수");
  const PortInfo* o = portOf(r, "o");
  ASSERT_NE(o, nullptr);
  ASSERT_EQ(o->concatItems.size(), 2u);
  EXPECT_EQ(o->topType, "concat");
  EXPECT_EQ(o->concatItems[0].portBits, "[1]");
  EXPECT_EQ(o->concatItems[1].portBits, "[0]");
  fs::remove_all(dir);
}

