#include <gtest/gtest.h>
#include <cstdio>
#include <filesystem>
#include <string>
#include "file_guard/TempPaths.h"
#include "file_guard/TextFile.h"
#include "file_guard/TimeStamp.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

// CLI가 크래시한 입력을 같은 코어 라이브러리로 분석·저장해 본다.
// stderr 표시로 어느 단계에서 멈추는지 CI 로그에 남긴다.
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
  std::fprintf(stderr, "[inproc] analyze status=%s modules=%zu\n",
               res.status.c_str(), res.modules.size());
  EXPECT_EQ(res.status, "ok");
  std::string err;
  const bool saved = saveExtractOutputs(cfg, res, nowStamp(), err);
  std::fprintf(stderr, "[inproc] saved=%d err=%s\n", saved ? 1 : 0,
               err.c_str());
  EXPECT_TRUE(saved) << err;
  EXPECT_TRUE(fs::exists(dir / "hostile_ports.xlsx"));
  fs::remove_all(dir);
}
