#include "top_link_util.h"
#include "top_link_fixture.h"
#include "top_link_wire_fixture.h"

using namespace tlink;

TEST(TopLinkWire, BitSlicesShareOnlyOverlappingBits) {
  const fs::path dir = freshDir("vpe_wire_slice");
  const std::string leaf = writeFile(dir / "leaf.v", twirefixture::kLeaf);
  const std::string top = writeFile(dir / "top.v",
      "module top4 (input wire sig);\n"
      "  wire [7:0] bus;\n"
      "  leaf u_a (.a(sig), .y(), .a4(bus[3:0]), .y4(bus[3:0]), .p(),\n"
      "            .c(1'b0));\n"
      "  leaf u_b (.a(sig), .y(), .a4(bus[3:0]), .y4(), .p(), .c(1'b0));\n"
      "  leaf u_c (.a(sig), .y(), .a4(bus[7:4]), .y4(), .p(), .c(1'b0));\n"
      "  leaf u_d (.a(sig), .y(), .a4(bus[5:2]), .y4(), .p(), .c(1'b0));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(portOf(r, "y4")->topNetName, "bus[3:0]");
  EXPECT_EQ(portOf(r, "y4")->connectedTo, "u_b, u_d");
  ExtractResult rc = runTop(leaf, top, dir, {{"leaf", "u_c"}});
  ASSERT_EQ(rc.status, "ok");
  EXPECT_EQ(portOf(rc, "a4")->topNetName, "bus[7:4]");
  EXPECT_EQ(portOf(rc, "a4")->connectedTo, "u_d");
  ExtractResult rb = runTop(leaf, top, dir, {{"leaf", "u_b"}});
  ASSERT_EQ(rb.status, "ok");
  EXPECT_EQ(portOf(rb, "a4")->connectedTo, "u_a, u_d");
  fs::remove_all(dir);
}

TEST(TopLinkWire, NonWirePortsLeaveConnectedToBlank) {
  const fs::path dir = freshDir("vpe_wire_blank");
  const std::string sub = writeFile(dir / "sub.v", tlinkfixture::kSub);
  const std::string top = writeFile(dir / "top.v", tlinkfixture::kTop);
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(portOf(r, "clk")->topType, "input");
  EXPECT_EQ(portOf(r, "clk")->connectedTo, "Top 포트");
  EXPECT_EQ(portOf(r, "din")->connectedTo, "Top 포트");
  EXPECT_EQ(portOf(r, "pad")->topType, "inout");
  EXPECT_EQ(portOf(r, "pad")->connectedTo, "Top 포트");
  EXPECT_EQ(portOf(r, "en")->topType, "const");
  EXPECT_EQ(portOf(r, "en")->connectedTo, "");
  EXPECT_EQ(portOf(r, "spare")->connectedTo, "");
  EXPECT_EQ(portOf(r, "dout")->topType, "wire");
  EXPECT_EQ(portOf(r, "dout")->connectedTo, "미연결");
  fs::remove_all(dir);
}
