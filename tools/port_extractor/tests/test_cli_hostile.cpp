#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <vector>
#include "cli_run_util.h"
#include "exporter/ExcelWriter.h"
#include "file_guard/TextFile.h"

using namespace vpe;
namespace fs = std::filesystem;

#ifdef VPE_CLI_AVAILABLE

TEST(CliHostile, ExtractsHostileFileAndReopensPreviousWorkbook) {
  const fs::path cli = cliutil::findCli();
  ASSERT_FALSE(cli.empty()) << "port_extract 실행 파일을 찾지 못함";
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
  EXPECT_EQ(cliutil::runCli(cli, cliutil::quoted(src)), 0);
  const fs::path xlsx = dir / "hostile_ports.xlsx";
  ASSERT_TRUE(fs::exists(xlsx));
  std::vector<std::string> row;
  std::string err;
  ASSERT_TRUE(readPortsSheetRow(xlsx.string(), "Ports", 2, row, err)) << err;
  ASSERT_EQ(row.size(), 6u);
  EXPECT_EQ(row[0], "input");
  EXPECT_EQ(row[1], "8");
  EXPECT_EQ(row[2], "module_bus");
  EXPECT_EQ(row[3], "");
  EXPECT_EQ(row[4], "");
  EXPECT_EQ(row[5], "");
  // 같은 파일을 두 번 돌려 PreviousReader가 새 결과를 읽는지 확인한다.
  EXPECT_EQ(cliutil::runCli(cli, cliutil::quoted(src)), 0);
  std::string report;
  ASSERT_TRUE(readAllBytes((dir / "hostile_ports_report.txt").string(),
                           report));
  EXPECT_NE(report.find("포트 수: 3"), std::string::npos);
  EXPECT_EQ(report.find("이전 Excel 읽기 실패"), std::string::npos);
  fs::remove_all(dir);
}

TEST(CliHostile, IncludeWarnsAndSvExtensionIsRejected) {
  const fs::path cli = cliutil::findCli();
  ASSERT_FALSE(cli.empty()) << "port_extract 실행 파일을 찾지 못함";
  const fs::path dir = fs::temp_directory_path() / "vpe_cli_hostile_bad";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path inc = dir / "inc.v";
  writeAllBytes(inc.string(),
      "`include \"x.v\"\nmodule inc (input a);\nendmodule\n");
  // 누락된 include는 경고로 남기고 포트는 계속 추출한다.
  EXPECT_EQ(cliutil::runCli(cli, cliutil::quoted(inc)), 1);
  EXPECT_TRUE(fs::exists(dir / "inc_ports.xlsx"));
  const fs::path sv = dir / "top.sv";
  writeAllBytes(sv.string(), "module top (input a);\nendmodule\n");
  EXPECT_EQ(cliutil::runCli(cli, cliutil::quoted(sv)), 2);
  EXPECT_FALSE(fs::exists(dir / "top_ports.xlsx"));
  // slang까지 간 뒤 구문 오류로 끝나는 입력.
  const fs::path syn = dir / "syn.v";
  writeAllBytes(syn.string(), "module syn (input a;\nendmodule\n");
  EXPECT_EQ(cliutil::runCli(cli, cliutil::quoted(syn)), 2);
  EXPECT_FALSE(fs::exists(dir / "syn_ports.xlsx"));
  fs::remove_all(dir);
}

#else
TEST(CliHostile, SkippedWithoutCliTarget) {
  GTEST_SKIP() << "vpe_cli 대상이 없는 빌드";
}
#endif
