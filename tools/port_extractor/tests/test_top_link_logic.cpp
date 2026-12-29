#include "top_link_util.h"
#include <string>

using namespace tlink;

TEST(TopLogic, AssignDriverWithAliasChain) {
  const fs::path dir = freshDir("vpe_logic_assign");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire en, output wire y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module regbank (input wire clk, output wire [7:0] q);\n"
      "endmodule\n"
      "module tb1 (input wire clk, output wire y_out);\n"
      "  wire [7:0] regb;\n"
      "  wire en_test;\n"
      "  regbank u_regbank (.clk(clk), .q(regb));\n"
      "  assign en_test = regb[4];\n"
      "  leaf u_dma (.en(en_test), .y(y_out));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* en = portOf(r, "en");
  ASSERT_NE(en, nullptr);
  EXPECT_EQ(en->topType, "wire");
  EXPECT_EQ(en->connectedTo, "Top assign");
  EXPECT_NE(en->checkNote.find("점검해 보세요: assign L7"),
            std::string::npos) << en->checkNote;
  EXPECT_NE(en->checkNote.find("(en_test = regb[4]"), std::string::npos);
  EXPECT_NE(en->checkNote.find("regb[4] ← u_regbank"),
            std::string::npos) << en->checkNote;
  EXPECT_EQ(en->checkInfo.kind, "assign");
  EXPECT_EQ(en->checkInfo.line, 7);
  EXPECT_EQ(en->checkInfo.endLine, 7);
  EXPECT_EQ(en->checkInfo.fileBase, "top.v");
  EXPECT_TRUE(en->checkInfo.topFile);
  EXPECT_EQ(portOf(r, "y")->connectedTo, "Top 포트");
  fs::remove_all(dir);
}


TEST(TopLogic, AlwaysFfDriverOnBitSlice) {
  const fs::path dir = freshDir("vpe_logic_ff");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire q4);\nendmodule\n");
  const std::string top = writeFile(dir / "top.sv",
      "module tb2 (input wire clk, input wire d);\n"
      "  reg [7:0] cnt;\n"
      "  always @(posedge clk) begin\n"
      "    cnt[4] <= d;\n"
      "  end\n"
      "  leaf u_l (.q4(cnt[4]));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "q4");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->topType, "reg");
  EXPECT_EQ(p->connectedTo, "Top FF");
  EXPECT_NE(p->checkNote.find("always @(posedge clk) L3~L5"),
            std::string::npos) << p->checkNote;
  EXPECT_EQ(p->checkInfo.kind, "ff");
  EXPECT_EQ(p->checkInfo.line, 3);
  EXPECT_EQ(p->checkInfo.endLine, 5);
  fs::remove_all(dir);
}

