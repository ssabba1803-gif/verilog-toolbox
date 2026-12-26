#include <gtest/gtest.h>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
#include "exporter/ExcelWriter.h"
#include "file_guard/TextFile.h"

using namespace vpe;
namespace fs = std::filesystem;

#ifdef VPE_CLI_PATH
namespace {
void prependQtPath() {
#ifdef _WIN32
  const char* qt = std::getenv("QT_ROOT_DIR");
  if (qt == nullptr) { return; }
  const char* old = std::getenv("PATH");
  std::string path = std::string(qt) + "/bin";
  if (old != nullptr) { path += ";" + std::string(old); }
  _putenv_s("PATH", path.c_str());
#endif
}
int runCli(const std::string& args) {
  prependQtPath();
  const std::string cmd = "\"" + std::string(VPE_CLI_PATH) + "\" " + args;
  return std::system(cmd.c_str());
}
std::string quoted(const fs::path& p) {
  return "\"" + p.string() + "\"";
}
}  // namespace
#endif

TEST(CliHostile, ExtractsHostileFileAndReopensPreviousWorkbook) {
#ifdef VPE_CLI_PATH
  const fs::path dir = fs::temp_directory_path() / "vpe_cli_hostile";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path src = dir / "hostile.v";
  writeAllBytes(src.string(),
      "module hostile_cli (\n"
      "  input [7:0] module_bus,   // 버스\n"
      "  output [3:0] Priority,\n"
      "  input [0:7] rev_bus\n"
      ");\nendmodule\n");
  EXPECT_EQ(runCli(quoted(src)), 0);
  const fs::path xlsx = dir / "hostile_ports.xlsx";
  ASSERT_TRUE(fs::exists(xlsx));
  std::vector<std::string> row;
  std::string err;
  ASSERT_TRUE(readPortsSheetRow(xlsx.string(), "Ports", 2, row, err)) << err;
  ASSERT_EQ(row.size(), 5u);
  EXPECT_EQ(row[0], "input");
  EXPECT_EQ(row[1], "8");
  EXPECT_EQ(row[2], "module_bus");
  EXPECT_EQ(row[3], "");
  EXPECT_EQ(row[4], "");
  // 같은 파일을 두 번 돌려 PreviousReader가 5열 결과를 읽는지 확인한다.
  EXPECT_EQ(runCli(quoted(src)), 0);
  std::string report;
  ASSERT_TRUE(readAllBytes((dir / "hostile_ports_report.txt").string(),
                           report));
  EXPECT_NE(report.find("포트 수: 3"), std::string::npos);
  EXPECT_EQ(report.find("이전 Excel 읽기 실패"), std::string::npos);
  fs::remove_all(dir);
#else
  GTEST_SKIP() << "vpe_cli 대상이 없는 빌드";
#endif
}

TEST(CliHostile, RejectsIncludeAndSvExtensionWithNonZeroExit) {
#ifdef VPE_CLI_PATH
  const fs::path dir = fs::temp_directory_path() / "vpe_cli_hostile_bad";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path inc = dir / "inc.v";
  writeAllBytes(inc.string(),
      "`include \"x.v\"\nmodule inc (input a);\nendmodule\n");
  EXPECT_NE(runCli(quoted(inc)), 0);
  EXPECT_FALSE(fs::exists(dir / "inc_ports.xlsx"));
  const fs::path sv = dir / "top.sv";
  writeAllBytes(sv.string(), "module top (input a);\nendmodule\n");
  EXPECT_NE(runCli(quoted(sv)), 0);
  EXPECT_FALSE(fs::exists(dir / "top_ports.xlsx"));
  fs::remove_all(dir);
#else
  GTEST_SKIP() << "vpe_cli 대상이 없는 빌드";
#endif
}
