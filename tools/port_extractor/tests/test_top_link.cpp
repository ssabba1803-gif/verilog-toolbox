#include "top_link_util.h"
#include "top_link_fixture.h"

using namespace tlink;

TEST(TopLink, FillsNetAndTypeForEveryKind) {
  const fs::path dir = freshDir("vpe_top_basic");
  const std::string sub = writeFile(dir / "sub.v", tlinkfixture::kSub);
  const std::string top = writeFile(dir / "top.v", tlinkfixture::kTop);
  ExtractResult r = runTop(sub, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  ASSERT_EQ(r.modules.size(), 1u);
  ASSERT_EQ(r.topLinks.size(), 1u);
  EXPECT_EQ(r.topLinks[0].instances.size(), 1u);
  EXPECT_EQ(r.topLinks[0].instances[0].path, "u_sub");
  const PortInfo* clk = portOf(r, "clk");
  const PortInfo* din = portOf(r, "din");
  const PortInfo* dout = portOf(r, "dout");
  const PortInfo* pad = portOf(r, "pad");
  const PortInfo* en = portOf(r, "en");
  const PortInfo* spare = portOf(r, "spare");
  ASSERT_NE(clk, nullptr);
  ASSERT_NE(din, nullptr);
  ASSERT_NE(dout, nullptr);
  ASSERT_NE(pad, nullptr);
  ASSERT_NE(en, nullptr);
  ASSERT_NE(spare, nullptr);
  EXPECT_EQ(clk->topNetName, "clk_sys");
  EXPECT_EQ(clk->topType, "input");
  EXPECT_EQ(din->topNetName, "w_data[7:0]");
  EXPECT_EQ(din->topType, "input");
  EXPECT_EQ(dout->topNetName, "mid");
  EXPECT_EQ(dout->topType, "wire");
  EXPECT_EQ(pad->topNetName, "io_pad");
  EXPECT_EQ(pad->topType, "inout");
  EXPECT_EQ(en->topNetName, "1'b0");
  EXPECT_EQ(en->topType, "const");
  EXPECT_EQ(spare->topNetName, "NC");
  EXPECT_EQ(spare->topType, "");
  fs::remove_all(dir);
}

TEST(TopLink, MultipleInstancesDefaultFirstThenChosen) {
  const fs::path dir = freshDir("vpe_top_multi");
  const std::string leaf = writeFile(dir / "leaf.v",
      "module leaf (input wire a, output wire y);\nendmodule\n");
  const std::string top = writeFile(dir / "top.v",
      "module top2 (input wire sig_a, output wire sig_b);\n"
      "  wire w0;\n  wire w1;\n"
      "  leaf u_ch0 (.a(sig_a), .y(w0));\n"
      "  leaf u_ch1 (.a(w1), .y(sig_b));\n"
      "endmodule\n");
  ExtractResult r = runTop(leaf, top, dir);
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  ASSERT_EQ(r.topLinks[0].instances.size(), 2u);
  EXPECT_EQ(r.topLinks[0].instances[0].path, "u_ch0");
  EXPECT_EQ(r.topLinks[0].instances[1].path, "u_ch1");
  EXPECT_EQ(r.topLinks[0].selected, 0);
  EXPECT_EQ(portOf(r, "a")->topNetName, "sig_a");
  EXPECT_EQ(portOf(r, "y")->topNetName, "w0");
  ExtractResult r2 = runTop(leaf, top, dir, {{"leaf", "u_ch1"}});
  ASSERT_EQ(r2.status, "ok");
  EXPECT_EQ(r2.topLinks[0].selected, 1);
  EXPECT_EQ(portOf(r2, "a")->topNetName, "w1");
  EXPECT_EQ(portOf(r2, "a")->topType, "wire");
  EXPECT_EQ(portOf(r2, "y")->topNetName, "sig_b");
  EXPECT_EQ(portOf(r2, "y")->topType, "output");
  fs::remove_all(dir);
}
