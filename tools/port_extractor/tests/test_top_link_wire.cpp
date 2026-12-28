#include "top_link_util.h"
#include "top_link_wire_fixture.h"

using namespace tlink;

TEST(TopLinkWire, OneToOneNamesPeerInstance) {
  const fs::path dir = freshDir("vpe_wire_one");
  const std::string leaf = writeFile(dir / "leaf.v", twirefixture::kLeaf);
  const std::string top = writeFile(dir / "top.v",
      "module top1 (input wire sig, output wire out);\n"
      "  wire mid;\n"
      "  leaf u_dma (.a(sig), .y(mid), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "  leaf u_ctrl (.a(mid), .y(out), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(portOf(r, "y")->topNetName, "mid");
  EXPECT_EQ(portOf(r, "y")->topType, "wire");
  EXPECT_EQ(portOf(r, "y")->connectedTo, "u_ctrl");
  EXPECT_EQ(portOf(r, "a")->connectedTo, "Top 포트");
  ExtractResult r2 = runTop(leaf, top, dir, {{"leaf", "u_ctrl"}});
  ASSERT_EQ(r2.status, "ok");
  EXPECT_EQ(portOf(r2, "a")->connectedTo, "u_dma");
  EXPECT_EQ(portOf(r2, "y")->connectedTo, "Top 포트");
  fs::remove_all(dir);
}

TEST(TopLinkWire, FanOutListsEveryPeerInOrder) {
  const fs::path dir = freshDir("vpe_wire_fan");
  const std::string leaf = writeFile(dir / "leaf.v", twirefixture::kLeaf);
  const std::string top = writeFile(dir / "top.v",
      "module top2 (input wire sig);\n"
      "  wire mid;\n"
      "  leaf u_a (.a(sig), .y(mid), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "  leaf u_b (.a(mid), .y(), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "  leaf u_c (.a(mid), .y(), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(portOf(r, "y")->connectedTo, "u_b, u_c");
  ExtractResult r2 = runTop(leaf, top, dir, {{"leaf", "u_b"}});
  ASSERT_EQ(r2.status, "ok");
  EXPECT_EQ(portOf(r2, "a")->connectedTo, "u_a, u_c");
  fs::remove_all(dir);
}

TEST(TopLinkWire, ExcludesSelfAndMarksUnconnected) {
  const fs::path dir = freshDir("vpe_wire_self");
  const std::string leaf = writeFile(dir / "leaf.v", twirefixture::kLeaf);
  const std::string top = writeFile(dir / "top.v",
      "module top3 (input wire sig);\n"
      "  wire w;\n"
      "  leaf u_solo (.a(w), .y(w), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(portOf(r, "a")->connectedTo, "미연결");
  EXPECT_EQ(portOf(r, "y")->connectedTo, "미연결");
  const std::string top2 = writeFile(dir / "top2.v",
      "module top4 (input wire sig);\n"
      "  wire w;\n"
      "  leaf u_solo (.a(w), .y(w), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "  leaf u_peer (.a(w), .y(), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
      "endmodule\n");
  ExtractResult r2 = runTop(leaf, top2, dir);
  ASSERT_EQ(r2.status, "ok");
  EXPECT_EQ(portOf(r2, "a")->connectedTo, "u_peer");
  EXPECT_EQ(portOf(r2, "y")->connectedTo, "u_peer");
  fs::remove_all(dir);
}
