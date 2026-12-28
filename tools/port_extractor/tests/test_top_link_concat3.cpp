#include "top_link_util.h"
#include "top_link_concat_util.h"

using namespace tlink;
using tlconcat::hasConcatDiag;

TEST(TopConcat, WarnsNestedReplicationExprUnsizedAndWidth) {
  const fs::path dir = freshDir("vpe_concat_warn");
  const std::string sub = writeFile(dir / "sub.v",
      "module sub (input wire [7:0] x, input wire a, input wire b);\n"
      "endmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module t5 (input wire a, input wire b);\n"
      "  sub u_sub (.x({2{a}}), .a({0}), .b({a & b}));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  EXPECT_TRUE(hasConcatDiag(r, "중첩/복제"));
  EXPECT_TRUE(hasConcatDiag(r, "폭 없는 상수"));
  EXPECT_TRUE(hasConcatDiag(r, "연산식"));
  EXPECT_TRUE(hasConcatDiag(r, "포트 b 1비트 vs 연접"));
  fs::remove_all(dir);
}

