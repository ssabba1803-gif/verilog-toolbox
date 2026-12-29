#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include "file_guard/PathUtil.h"
#include "parser/AutoTopDetect.h"
#include "top_link_util.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
std::string writeText(const fs::path& dir, const std::string& name,
                      const std::string& body) {
  return tlink::writeFile(dir / name, body);
}
}  // namespace

TEST(AutoTopDetect, FindsFolderFileThatInstantiatesModule) {
  const fs::path dir = tlink::freshDir("vpe_auto_top_find");
  const std::string dma = writeText(dir, "dma_core.v",
      "module dma_core (input wire clk, output wire y);\nendmodule\n");
  const std::string top = writeText(dir, "chip_top.v",
      "module chip_top (input wire clk, output wire y);\n"
      "  dma_core u_dma (.clk(clk), .y(y));\n"
      "endmodule\n");
  writeText(dir, "other.v", "module other (input wire a);\nendmodule\n");
  const std::vector<std::string> got =
      findAutoTopCandidates(dma, "dma_core");
  ASSERT_EQ(got.size(), 1u);
  EXPECT_EQ(pathKey(got[0]), pathKey(top));
  fs::remove_all(dir);
}

TEST(AutoTopDetect, IgnoresCommentsDefinitionsAndOtherModules) {
  const fs::path dir = tlink::freshDir("vpe_auto_top_skip");
  const std::string dma = writeText(dir, "dma_core.v",
      "module dma_core (input wire clk);\nendmodule\n");
  writeText(dir, "comment.v",
      "module c1 (input wire clk);\n"
      "  // dma_core u_fake (.clk(clk));\n"
      "  /* dma_core u_also_fake (.clk(clk)); */\n"
      "endmodule\n");
  writeText(dir, "def.v", "module dma_core (input wire clk);\nendmodule\n");
  writeText(dir, "decl.v",
      "module d (input wire clk);\n  wire dma_core;\nendmodule\n");
  EXPECT_TRUE(findAutoTopCandidates(dma, "dma_core").empty());
  fs::remove_all(dir);
}

TEST(AutoTopDetect, ParameterizedInstantiationCountsAndTopNameFirst) {
  const fs::path dir = tlink::freshDir("vpe_auto_top_param");
  const std::string dma = writeText(dir, "dma_core.v",
      "module dma_core #(parameter W = 8) (input wire clk);\nendmodule\n");
  writeText(dir, "a_wrap.v",
      "module a_wrap (input wire clk);\n"
      "  dma_core #(.W(16)) u_dma (.clk(clk));\nendmodule\n");
  const std::string top = writeText(dir, "z_top.v",
      "module z_top (input wire clk);\n"
      "  dma_core #(.W(4)) u_top (.clk(clk));\nendmodule\n");
  const std::vector<std::string> got =
      findAutoTopCandidates(dma, "dma_core");
  ASSERT_EQ(got.size(), 2u);
  EXPECT_EQ(pathKey(got[0]), pathKey(top));
  fs::remove_all(dir);
}

TEST(AutoTopDetect, EmptyInputsReturnEmpty) {
  EXPECT_TRUE(findAutoTopCandidates("", "dma_core").empty());
  EXPECT_TRUE(findAutoTopCandidates("/no/such/dir/a.v", "").empty());
}

TEST(AutoTopDetect, IgnoresModuleTextAndCommentMarkersInStrings) {
  const fs::path dir = tlink::freshDir("vpe_auto_top_string");
  const std::string dma = writeText(dir, "dma_core.v",
      "module dma_core (input wire clk, output wire y);\nendmodule\n");
  const std::string logTop = writeText(dir, "log_top.v",
      "module log_top (input wire clk, output wire y);\n"
      "  initial $display(\"module dma_core // not a def\");\n"
      "  dma_core u_dma (.clk(clk), .y(y));\n"
      "endmodule\n");
  const std::string slashTop = writeText(dir, "slash_top.v",
      "module slash_top (input wire clk, output wire y);\n"
      "  initial $display(\"/* not a comment\");\n"
      "  dma_core u_dma2 (.clk(clk), .y(y));\n"
      "endmodule\n");
  const std::vector<std::string> got =
      findAutoTopCandidates(dma, "dma_core");
  ASSERT_EQ(got.size(), 2u);
  EXPECT_EQ(pathKey(got[0]), pathKey(logTop));
  EXPECT_EQ(pathKey(got[1]), pathKey(slashTop));
  fs::remove_all(dir);
}
