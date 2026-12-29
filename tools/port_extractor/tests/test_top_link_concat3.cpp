#include "top_link_util.h"
#include "top_link_concat_util.h"

using namespace tlink;
using tlconcat::hasConcatDiag;

TEST(TopConcat, WarnsNestedExprUnsizedAndBreaksPort) {
  const fs::path dir = freshDir("vpe_concat_warn");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [7:0] x, input wire a, input wire b);\n"
      "endmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t5 (input wire a, input wire b);\n"
      "  sub u_sub (.x({a,{a, b}}), .a({0}), .b({a & b}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  EXPECT_TRUE(hasConcatDiag(r, "중첩"));
  EXPECT_TRUE(hasConcatDiag(r, "폭 없는 상수"));
  EXPECT_TRUE(hasConcatDiag(r, "연산식"));
  // skip이 나온 포트는 '분해 불가'로 표시되고 폭 합 경고는 내지 않는다.
  EXPECT_FALSE(hasConcatDiag(r, "비트 불일치"));
  const PortInfo* x = portOf(r, "x");
  ASSERT_NE(x, nullptr);
  ASSERT_EQ(x->concatItems.size(), 2u);
  EXPECT_EQ(x->concatItems[0].portBits, "[7]");
  EXPECT_EQ(x->concatItems[1].portBits, "분해 불가");
  const PortInfo* a = portOf(r, "a");
  ASSERT_NE(a, nullptr);
  ASSERT_EQ(a->concatItems.size(), 1u);
  EXPECT_EQ(a->concatItems[0].portBits, "분해 불가");
  const PortInfo* b = portOf(r, "b");
  ASSERT_NE(b, nullptr);
  ASSERT_EQ(b->concatItems.size(), 1u);
  EXPECT_EQ(b->concatItems[0].portBits, "분해 불가");
  EXPECT_EQ(b->concatItems[0].type, "skip");
  fs::remove_all(dir);
}
