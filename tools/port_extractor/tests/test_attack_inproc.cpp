#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include "file_guard/TempPaths.h"
#include "file_guard/TextFile.h"
#include "file_guard/TimeStamp.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

// CLI가 다루던 입력을 같은 코어 라이브러리로 분석·저장해 보는 회귀 테스트.
TEST(AttackInProc, AnalyzeAndSaveHostileSource) {
  const fs::path dir = fs::temp_directory_path() / "vpe_inproc_hostile";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path src = dir / "hostile.v";
  writeAllBytes(src.string(),
      "module hostile_cli (\n"
      "  input [7:0] module_bus,   // 버스\n"
      "  output [3:0] Priority,\n"
      "  input [0:7] rev_bus\n"
      ");\nendmodule\n");
  ExtractConfig cfg;
  cfg.inputFiles = {src.string()};
  SlangFrontend fe;
  ExtractResult res = analyzeInputs(cfg, fe, tempBaseDir());
  if (res.parserVersion.find("미연결") != std::string::npos) {
    GTEST_SKIP() << "slang 미연결 빌드";
  }
  EXPECT_EQ(res.status, "ok");
  std::string err;
  const bool saved = saveExtractOutputs(cfg, res, nowStamp(), err);
  EXPECT_TRUE(saved) << err;
  EXPECT_TRUE(fs::exists(dir / "hostile_ports.xlsx"));
  fs::remove_all(dir);
}
