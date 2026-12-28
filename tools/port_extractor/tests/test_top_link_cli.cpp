#include <gtest/gtest.h>
#include <filesystem>
#include "cli_run_util.h"
#include "file_guard/TextFile.h"

using namespace vpe;
namespace fs = std::filesystem;

#ifdef VPE_CLI_AVAILABLE
TEST(TopLinkCli, TopFileDefaultNameAndOutOption) {
  const fs::path cli = cliutil::findCli();
  ASSERT_FALSE(cli.empty()) << "port_extract 실행 파일을 찾지 못함";
  const fs::path dir = fs::temp_directory_path() / "vpe_top_cli";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path leaf = dir / "leaf.v";
  const fs::path top = dir / "top.v";
  writeAllBytes(leaf.string(),
      "module leaf (input wire a, output wire y);\nendmodule\n");
  writeAllBytes(top.string(),
      "module topc (input wire sig, output wire out);\n"
      "  wire mid;\n"
      "  leaf u_dma (.a(sig), .y(mid));\n"
      "  leaf u_ctrl (.a(mid), .y(out));\n"
      "endmodule\n");
  const std::string base =
      cliutil::quoted(leaf) + " --top-file " + cliutil::quoted(top);
  ASSERT_EQ(cliutil::runCli(cli, base), 0);
  EXPECT_TRUE(fs::exists(dir / "u_dma.xlsx"));
  EXPECT_FALSE(fs::exists(dir / "leaf_ports.xlsx"));
  const fs::path outDir = dir / "chosen";
  ASSERT_EQ(cliutil::runCli(cli, base + " --out " +
                            cliutil::quoted(outDir)), 0);
  EXPECT_TRUE(fs::exists(outDir / "u_dma.xlsx"));
  const fs::path custom = outDir / "custom.xlsx";
  ASSERT_EQ(cliutil::runCli(cli, base + " --out " +
                            cliutil::quoted(custom)), 0);
  EXPECT_TRUE(fs::exists(custom));
  fs::remove_all(dir);
}
#else
TEST(TopLinkCli, SkippedWithoutCliTarget) {
  GTEST_SKIP() << "vpe_cli 대상이 없는 빌드";
}
#endif
