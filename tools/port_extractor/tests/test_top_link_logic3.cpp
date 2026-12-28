#include "top_link_util.h"
#include <string>

using namespace tlink;

namespace {
bool hasCode(const ExtractResult& r, const std::string& code) {
  return diagOf(r, code) != nullptr;
}
}  // namespace

TEST(TopLogic, MultiDriverWarning) {
  const fs::path dir = freshDir("vpe_logic_multi");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire en);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module tb8 (input wire clk, input wire d);\n"
      "  wire sig;\n"
      "  leaf u_l (.en(sig));\n"
      "  assign sig = clk;\n"
      "  assign sig = d;\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  EXPECT_TRUE(hasCode(r, "vpe-top-logic-multidriver"));
  const PortInfo* p = portOf(r, "en");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "Top assign");
  EXPECT_NE(p->checkNote.find("assign L4"), std::string::npos);
  fs::remove_all(dir);
}


TEST(TopLogic, IncludeFileLineNumber) {
  const fs::path dir = freshDir("vpe_logic_inc");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire en);\nendmodule\n");
  writeFile(dir / "assigns.vh", "assign en_test = regb[4];\n");
  const std::string top = writeFile(dir / "top.v",
      "module regbank (input wire clk, output wire [7:0] q);\n"
      "endmodule\n"
      "module tb9 (input wire clk);\n"
      "  wire [7:0] regb;\n"
      "  wire en_test;\n"
      "  regbank u_regbank (.clk(clk), .q(regb));\n"
      "  `include \"assigns.vh\"\n"
      "  leaf u_dma (.en(en_test));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "en");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "Top assign");
  EXPECT_NE(p->checkNote.find("assign assigns.vh:1"), std::string::npos)
      << p->checkNote;
  fs::remove_all(dir);
}
