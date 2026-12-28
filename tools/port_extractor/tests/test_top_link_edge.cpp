#include "top_link_util.h"

using namespace tlink;

TEST(TopLinkEdge, UnknownOtherModuleStillFindsInstance) {
  const fs::path dir = freshDir("vpe_top_edge1");
  const std::string leaf = writeFile(dir / "leaf.v",
      "module leaf (input wire a, output wire y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module topu (input wire sig, output wire out);\n"
      "  unknown_ip u_ip (.x(sig));\n"
      "  leaf u0 (.a(sig), .y(out));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  EXPECT_EQ(r.status, "warning");
  ASSERT_EQ(r.topLinks.size(), 1u);
  EXPECT_EQ(r.topLinks[0].instances.size(), 1u);
  EXPECT_EQ(portOf(r, "a")->topNetName, "sig");
  EXPECT_EQ(portOf(r, "y")->topType, "output");
  EXPECT_EQ(diagOf(r, "vpe-top-instance"), nullptr);
  fs::remove_all(dir);
}

TEST(TopLinkEdge, MissingTopIncludeWarnsAndStillLinks) {
  const fs::path dir = freshDir("vpe_top_edge2");
  const std::string leaf = writeFile(dir / "leaf.v",
      "module leaf (input wire a, output wire [7:0] y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "`include \"nothere.vh\"\n"
      "module topm (input wire sig);\n"
      "  wire [7:0] out8;\n"
      "  leaf u0 (.a(sig), .y(out8));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  EXPECT_EQ(r.status, "warning");
  ASSERT_NE(diagOf(r, "vpe-include-missing"), nullptr);
  EXPECT_EQ(portOf(r, "a")->topNetName, "sig");
  EXPECT_EQ(portOf(r, "y")->topNetName, "out8");
  EXPECT_EQ(portOf(r, "y")->topType, "wire");
  fs::remove_all(dir);
}

TEST(TopLinkEdge, TopIncludingSubFileDoesNotDuplicate) {
  const fs::path dir = freshDir("vpe_top_edge3");
  const std::string leaf = writeFile(dir / "leaf.v",
      "module leaf (input wire a, output wire y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "`include \"leaf.v\"\n"
      "module topi (input wire sig, output wire out);\n"
      "  leaf u0 (.a(sig), .y(out));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  ASSERT_EQ(r.topLinks[0].instances.size(), 1u);
  EXPECT_EQ(portOf(r, "a")->topNetName, "sig");
  fs::remove_all(dir);
}

TEST(TopLinkEdge, TopSameAsInputFindsNoInstance) {
  const fs::path dir = freshDir("vpe_top_edge4");
  const std::string solo = writeFile(dir / "solo.v",
      "module solo (input wire a, output wire y);\nendmodule\n");
  ExtractResult r = runTop(solo, solo, dir);
  EXPECT_EQ(r.status, "warning");
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].ports.size(), 2u);
  EXPECT_NE(diagOf(r, "vpe-top-instance"), nullptr);
  EXPECT_EQ(portOf(r, "a")->topNetName, "");
  fs::remove_all(dir);
}
