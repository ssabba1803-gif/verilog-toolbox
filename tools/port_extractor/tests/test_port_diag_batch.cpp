#include "realworld_util.h"
#include "pipeline/FolderBatch.h"
#include "top_link_util.h"

using namespace rw;

TEST(PortDiagBatch, FolderBatchMissingSubmoduleZeroWarnings) {
  const fs::path dir = freshDir("vpe_diag_batch");
  const std::string top = writeFile(dir / "top.v",
      "module top (input clk, input [7:0] d, output reg [7:0] q);\n"
      "  missing_sub u_sub (.clk(clk), .d(d), .q(q));\n"
      "  always @(posedge clk) begin\n"
      "    case (d[1:0])\n"
      "      2'd0: q <= 8'd0;\n"
      "    endcase\n"
      "  end\n"
      "endmodule\n");
  ExtractConfig cfg;
  cfg.outputDir = (dir / "out").string();
  SlangFrontend fe;
  const BatchResult res = extractBatch({top}, cfg, fe,
      (dir / "tmp").string(), "S1");
  ASSERT_TRUE(res.ok);
  ASSERT_EQ(res.items.size(), 1u);
  EXPECT_TRUE(res.items[0].ok);
  EXPECT_EQ(res.items[0].warningCount, 0);
  EXPECT_EQ(res.items[0].errorCount, 0);
  EXPECT_EQ(res.items[0].moduleName, "top");
  EXPECT_EQ(res.items[0].portCount, 3);
  fs::remove_all(dir);
}

TEST(PortDiagBatch, TopLinkIgnoresUndefinedSubmoduleNoise) {
  const fs::path dir = tlink::freshDir("vpe_diag_tlink");
  const std::string leaf = tlink::writeFile(dir / "leaf.v",
      "module leaf (input wire a, output reg y);\n"
      "  always @(*) begin\n"
      "    case (a)\n"
      "      1'b0: y = 1'b0;\n"
      "    endcase\n"
      "  end\n"
      "endmodule\n");
  const std::string top = tlink::writeFile(dir / "top.v",
      "module topu (input wire sig, output wire out);\n"
      "  unknown_ip u_ip (.x(sig));\n"
      "  leaf u0 (.a(sig), .y(out));\n"
      "endmodule\n");
  ExtractResult r = tlink::runTop(leaf, top, dir);
  EXPECT_EQ(r.status, "ok");
  EXPECT_TRUE(r.diagnostics.empty());
  ASSERT_EQ(r.topLinks.size(), 1u);
  EXPECT_EQ(r.topLinks[0].instances.size(), 1u);
  EXPECT_EQ(tlink::portOf(r, "a")->topNetName, "sig");
  fs::remove_all(dir);
}
