#include "top_link_util.h"
#include <string>

using namespace tlink;

TEST(TopLogic, AlwaysHeadFromAstAcrossLinesAndComments) {
  const fs::path dir = freshDir("vpe_logic_head_ast");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire q4);\nendmodule\n");
  const std::string top = writeFile(dir / "top.sv",
      "module tb2 (input wire clk, input wire rst_n, input wire d);\n"
      "  reg [7:0] cnt;\n"
      "  always @(\n"
      "      posedge clk or  // 주석이 끼어도\n"
      "      negedge rst_n\n"
      "  ) begin\n"
      "    cnt[4] <= d;\n"
      "  end\n"
      "  leaf u_l (.q4(cnt[4]));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "q4");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "Top FF");
  EXPECT_NE(p->checkNote.find("always @(posedge clk or negedge rst_n)"),
            std::string::npos) << p->checkNote;
  EXPECT_EQ(p->checkInfo.kind, "ff");
  fs::remove_all(dir);
}

TEST(TopLogic, AlwaysStarHeadFromAst) {
  const fs::path dir = freshDir("vpe_logic_head_star");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire q4);\nendmodule\n");
  const std::string top = writeFile(dir / "top.sv",
      "module tb3 (input wire d);\n"
      "  reg [7:0] cnt;\n"
      "  always @* begin\n"
      "    cnt[4] = d;\n"
      "  end\n"
      "  leaf u_l (.q4(cnt[4]));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "q4");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "Top comb");
  EXPECT_NE(p->checkNote.find("always @* L3~L5"), std::string::npos)
      << p->checkNote;
  fs::remove_all(dir);
}

TEST(TopLogic, AlwaysFfKeywordKeepsEdgeHead) {
  const fs::path dir = freshDir("vpe_logic_head_ff");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire q4);\nendmodule\n");
  const std::string top = writeFile(dir / "top.sv",
      "module tb4 (input wire clk, input wire d);\n"
      "  reg [7:0] cnt;\n"
      "  always_ff @(posedge clk) begin\n"
      "    cnt[4] <= d;\n"
      "  end\n"
      "  leaf u_l (.q4(cnt[4]));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "q4");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "Top FF");
  EXPECT_NE(p->checkNote.find("always @(posedge clk) L3~L5"),
            std::string::npos) << p->checkNote;
  fs::remove_all(dir);
}
