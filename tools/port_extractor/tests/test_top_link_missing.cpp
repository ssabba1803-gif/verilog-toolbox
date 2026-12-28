#include "top_link_util.h"
#include "top_link_fixture.h"

using namespace tlink;

TEST(TopLink, MissingInstanceWarnsAndKeepsPorts) {
  const fs::path dir = freshDir("vpe_top_missing");
  const std::string sub = writeFile(dir / "sub.v", tlinkfixture::kSub);
  const std::string top = writeFile(dir / "top.v",
      "module other (input wire a, output wire y);\nendmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].ports.size(), 6u);
  ASSERT_EQ(r.topLinks.size(), 1u);
  EXPECT_TRUE(r.topLinks[0].instances.empty());
  const Diagnostic* d = diagOf(r, "vpe-top-instance");
  ASSERT_NE(d, nullptr);
  EXPECT_EQ(d->severity, Severity::Warning);
  EXPECT_EQ(d->stage, "Top 연동");
  EXPECT_NE(d->message.find("sub"), std::string::npos);
  EXPECT_NE(d->fixHint.find("sub"), std::string::npos);
  EXPECT_EQ(portOf(r, "clk")->topNetName, "");
  fs::remove_all(dir);
}

TEST(TopLink, UnreadableTopFileWarnsAndKeepsPorts) {
  const fs::path dir = freshDir("vpe_top_nofile");
  const std::string sub = writeFile(dir / "sub.v", tlinkfixture::kSub);
  ExtractResult r = runTop(sub, (dir / "nope.v").string(), dir);
  EXPECT_EQ(r.status, "warning");
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].ports.size(), 6u);
  ASSERT_FALSE(r.diagnostics.empty());
  EXPECT_EQ(r.diagnostics[0].severity, Severity::Warning);
  EXPECT_EQ(r.diagnostics[0].stage, "Top 연동");
  EXPECT_EQ(portOf(r, "clk")->topNetName, "");
  fs::remove_all(dir);
}

TEST(TopLink, TopSyntaxErrorReportsFileLineAndKeepsPorts) {
  const fs::path dir = freshDir("vpe_top_syntax");
  const std::string sub = writeFile(dir / "sub.v",
      "module leaf (input wire a, output wire y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module topbad (input wire sig);\n"
      "  leaf u0 (.a(sig), .y(mid))\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  EXPECT_EQ(r.status, "warning");
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].ports.size(), 2u);
  bool found = false;
  for (const Diagnostic& d : r.diagnostics) {
    if (d.stage != "Top 연동" || d.line <= 0) { continue; }
    EXPECT_EQ(d.severity, Severity::Warning);
    EXPECT_FALSE(d.fixHint.empty());
    EXPECT_FALSE(d.snippet.empty());
    found = true;
  }
  EXPECT_TRUE(found);
  fs::remove_all(dir);
}

TEST(TopLink, TopWithIncludeHeaderResolves) {
  const fs::path dir = freshDir("vpe_top_include");
  const std::string sub = writeFile(dir / "sub.v",
      "module leaf (input wire a, output wire [7:0] y);\nendmodule\n");
  writeFile(dir / "defs.vh", "`define BUS_W 8\n");
  const std::string top = writeFile(dir / "top.v",
      "`include \"defs.vh\"\n"
      "module topinc (input wire sig);\n"
      "  wire [`BUS_W-1:0] mid;\n"
      "  leaf u0 (.a(sig), .y(mid));\n"
      "endmodule\n");
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(portOf(r, "a")->topNetName, "sig");
  EXPECT_EQ(portOf(r, "a")->topType, "input");
  EXPECT_EQ(portOf(r, "y")->topNetName, "mid");
  EXPECT_EQ(portOf(r, "y")->topType, "wire");
  fs::remove_all(dir);
}
