#include "top_link_util.h"
#include "top_link_wire_fixture.h"
#include "exporter/SaveName.h"

using namespace tlink;

namespace {
const char* kTopSave =
    "module topsave (input wire sig, output wire out);\n"
    "  wire mid;\n"
    "  leaf u_dma (.a(sig), .y(mid), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
    "  leaf u_ctrl (.a(mid), .y(out), .a4(4'b0), .y4(), .p(), .c(1'b0));\n"
    "endmodule\n";
}

TEST(TopLinkSave, DefaultFileNameIsSelectedInstance) {
  const fs::path dir = freshDir("vpe_wire_save");
  const std::string leaf = writeFile(dir / "leaf.v", twirefixture::kLeaf);
  const std::string top = writeFile(dir / "top.v", kTopSave);
  for (const char* inst : {"u_dma", "u_ctrl"}) {
    ExtractConfig cfg;
    cfg.inputFiles = {leaf};
    cfg.allowSvExtension = true;
    cfg.topFile = top;
    cfg.topInstanceChoice["leaf"] = inst;
    SlangFrontend fe;
    ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
    ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
    ASSERT_EQ(saveBaseName(r), inst);
    std::string err;
    ASSERT_TRUE(saveExtractOutputs(cfg, r, "20261228", err)) << err;
    EXPECT_TRUE(fs::exists(dir / (std::string(inst) + ".xlsx")));
  }
  ExtractConfig out;
  out.inputFiles = {leaf};
  out.allowSvExtension = true;
  out.topFile = top;
  out.outputDir = pathToUtf8(dir / "chosen");
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(out, fe, (dir / "tmp").string());
  std::string err;
  ASSERT_TRUE(saveExtractOutputs(out, r, "20261228", err)) << err;
  EXPECT_TRUE(fs::exists(dir / "chosen" / "u_dma.xlsx"));
  EXPECT_FALSE(fs::exists(dir / "u_dma_ports.xlsx"));
  fs::remove_all(dir);
}

TEST(TopLinkSave, SanitizesNameAndKeepsDefaultWithoutTop) {
  EXPECT_EQ(sanitizeFileStem("a/b\\c:d*e?f\"g<h>i|j"),
            "a_b_c_d_e_f_g_h_i_j");
  ExtractResult none;
  none.inputFile = "/work/korean/sub_mod.v";
  EXPECT_EQ(saveBaseName(none), "sub_mod_ports");
  ExtractResult gen;
  gen.inputFile = "/work/leaf.v";
  gen.topLinks.resize(1);
  gen.topLinks[0].instances.resize(2);
  gen.topLinks[0].instances[0].path = "g_ch[0].u_rep";
  gen.topLinks[0].instances[1].path = "g_ch[1].u_rep";
  gen.topLinks[0].selected = 1;
  EXPECT_EQ(saveBaseName(gen), "g_ch[1].u_rep");
  gen.topLinks[0].instances[1].path = "g_ch/1:x";
  EXPECT_EQ(saveBaseName(gen), "g_ch_1_x");
}
