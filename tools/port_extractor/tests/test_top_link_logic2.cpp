#include "top_link_util.h"
#include <string>

using namespace tlink;

namespace {
bool hasCode(const ExtractResult& r, const std::string& code) {
  return diagOf(r, code) != nullptr;
}
}  // namespace

TEST(TopLogic, AlwaysCombDriver) {
  const fs::path dir = freshDir("vpe_logic_comb");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire [3:0] x);\nendmodule\n");
  const std::string top = writeFile(dir / "top.sv",
      "module tb3 (input wire [3:0] a, input wire b);\n"
      "  reg [3:0] cnt;\n"
      "  always_comb begin\n"
      "    cnt = a;\n"
      "  end\n"
      "  leaf u_l (.x(cnt));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "x");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->topType, "reg");
  EXPECT_EQ(p->connectedTo, "Top comb");
  EXPECT_NE(p->checkNote.find("점검해 보세요: always_comb L3"),
            std::string::npos) << p->checkNote;
  EXPECT_EQ(p->checkInfo.kind, "comb");
  EXPECT_EQ(p->checkInfo.line, 3);
  fs::remove_all(dir);
}


TEST(TopLogic, ReadOnlyNetAndUndrivenWarning) {
  const fs::path dir = freshDir("vpe_logic_read");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire en);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module tb4 (input wire clk, output wire y);\n"
      "  wire ro;\n"
      "  assign y = ro;\n"
      "  leaf u_l (.en(ro));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  const PortInfo* p = portOf(r, "en");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "Top 로직 입력");
  EXPECT_NE(p->checkNote.find("assign L3에서 읽기만 함"),
            std::string::npos) << p->checkNote;
  EXPECT_EQ(p->checkInfo.kind, "read");
  EXPECT_EQ(p->checkInfo.srcKind, "assign");
  EXPECT_EQ(p->checkInfo.line, 3);
  EXPECT_TRUE(hasCode(r, "vpe-top-logic-undriven"));
  fs::remove_all(dir);
}


TEST(TopLogic, InstanceAndLogicCoOccur) {
  const fs::path dir = freshDir("vpe_logic_both");
  const std::string sub = writeFile(dir / "leaf.v",
      "module leaf (input wire en);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module tb6 (input wire clk);\n"
      "  wire mid;\n"
      "  leaf u_a (.en(mid));\n"
      "  leaf u_b (.en(mid));\n"
      "  assign mid = clk;\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  const PortInfo* p = portOf(r, "en");
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p->connectedTo, "u_b, Top assign L5");
  EXPECT_NE(p->checkNote.find("assign L5"), std::string::npos);
  fs::remove_all(dir);
}

