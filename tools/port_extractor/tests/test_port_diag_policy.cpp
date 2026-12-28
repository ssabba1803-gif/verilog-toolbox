#include "realworld_util.h"

using namespace rw;

TEST(PortDiagPolicy, UndefinedSubmoduleNoWarning) {
  const fs::path dir = freshDir("vpe_diag_sub");
  const std::string top = writeFile(dir / "top.v",
      "module top (input clk, input [7:0] d, output [7:0] q);\n"
      "  sub_foo u_sub (.clk(clk), .d(d), .q(q));\n"
      "endmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  EXPECT_EQ(r.status, "ok");
  EXPECT_TRUE(r.diagnostics.empty());
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].name, "top");
  ASSERT_EQ(r.modules[0].ports.size(), 3u);
  EXPECT_EQ(r.modules[0].ports[0].name, "clk");
  EXPECT_EQ(r.modules[0].ports[0].direction, "input");
  EXPECT_EQ(r.modules[0].ports[0].bitDepth, 1);
  EXPECT_EQ(r.modules[0].ports[1].name, "d");
  EXPECT_EQ(r.modules[0].ports[1].bitDepth, 8);
  EXPECT_EQ(r.modules[0].ports[2].name, "q");
  EXPECT_EQ(r.modules[0].ports[2].direction, "output");
  EXPECT_EQ(r.modules[0].ports[2].bitDepth, 8);
  fs::remove_all(dir);
}

TEST(PortDiagPolicy, ParameterizedUndefinedSubmoduleNoWarning) {
  const fs::path dir = freshDir("vpe_diag_psub");
  const std::string top = writeFile(dir / "psub.v",
      "module psub #(parameter W = 8) (\n"
      "  input [W-1:0] a, output [W-1:0] y);\n"
      "  unknown_ip #(.W(W)) u (.a(a), .y(y));\n"
      "endmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  EXPECT_EQ(r.status, "ok");
  EXPECT_TRUE(r.diagnostics.empty());
  ASSERT_EQ(r.modules.size(), 1u);
  ASSERT_EQ(r.modules[0].ports.size(), 2u);
  EXPECT_EQ(r.modules[0].ports[0].name, "a");
  EXPECT_EQ(r.modules[0].ports[0].bitDepth, 8);
  EXPECT_EQ(r.modules[0].ports[1].name, "y");
  EXPECT_EQ(r.modules[0].ports[1].bitDepth, 8);
  fs::remove_all(dir);
}

TEST(PortDiagPolicy, BodyCaseAndWidthWarningsIgnored) {
  const fs::path dir = freshDir("vpe_diag_body");
  const std::string top = writeFile(dir / "body.v",
      "module body_top (input clk, input [1:0] sel, input [7:0] a,\n"
      "  output reg [7:0] y, output wire [7:0] z);\n"
      "  wire [15:0] wide = a;\n"
      "  assign z = wide;\n"
      "  always @(posedge clk) begin\n"
      "    case (sel)\n"
      "      2'd0: y <= a;\n"
      "      2'd1: y <= a + 8'd1;\n"
      "    endcase\n"
      "  end\n"
      "  sub_unknown u_sub (.a(a), .y());\n"
      "endmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  EXPECT_EQ(r.status, "ok");
  EXPECT_TRUE(r.diagnostics.empty());
  ASSERT_EQ(r.modules.size(), 1u);
  ASSERT_EQ(r.modules[0].ports.size(), 5u);
  EXPECT_EQ(r.modules[0].ports[4].name, "z");
  EXPECT_EQ(r.modules[0].ports[4].bitDepth, 8);
  fs::remove_all(dir);
}
