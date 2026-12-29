#include <gtest/gtest.h>
#include <chrono>
#include <filesystem>
#include <string>
#include "file_guard/TempPaths.h"
#include "file_guard/TextFile.h"
#include "file_guard/TimeStamp.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

// 깊게 깨진 한 줄(수만 겹친 주석)이 진단 폭주로 멈추지 않고,
// 진단 수가 상한과 요약 진단으로 묶이는지 확인한다.
TEST(DiagScale, DeepNestedCommentsStayBoundedAndFast) {
  const fs::path dir = fs::temp_directory_path() / "vpe_diag_scale";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path src = dir / "nested.v";
  std::string body;
  body.reserve(200000);
  for (int i = 0; i < 100000; ++i) { body += "/*"; }
  body += "*/ module m(input a); endmodule\n";
  writeAllBytes(src.string(), body);
  ExtractConfig cfg;
  cfg.inputFiles = {src.string()};
  SlangFrontend fe;
  const auto t0 = std::chrono::steady_clock::now();
  ExtractResult res = analyzeInputs(cfg, fe, tempBaseDir());
  const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::steady_clock::now() - t0).count();
  fs::remove_all(dir);
  if (res.parserVersion.find("미연결") != std::string::npos) {
    GTEST_SKIP() << "slang 미연결 빌드";
  }
  EXPECT_EQ(res.status, "error");
  EXPECT_LE(res.diagnostics.size(), 220u);
  bool hasCap = false;
  for (const Diagnostic& d : res.diagnostics) {
    if (d.code.find("vpe-diag-cap") != std::string::npos) { hasCap = true; }
  }
  EXPECT_TRUE(hasCap);
  EXPECT_LT(ms, 10000);
}

// 아주 긴 한 줄도 진단 스니펫은 100자 내외로 잘리고 끝에 ...가 붙는다.
TEST(DiagScale, LongLineSnippetIsTruncatedNotCopied) {
  const fs::path dir = fs::temp_directory_path() / "vpe_diag_snippet";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path src = dir / "long.v";
  std::string body = "module m(input a); wire 1bad; //";
  body.append(60000, 'x');
  body += "\nendmodule\n";
  writeAllBytes(src.string(), body);
  ExtractConfig cfg;
  cfg.inputFiles = {src.string()};
  SlangFrontend fe;
  ExtractResult res = analyzeInputs(cfg, fe, tempBaseDir());
  fs::remove_all(dir);
  if (res.parserVersion.find("미연결") != std::string::npos) {
    GTEST_SKIP() << "slang 미연결 빌드";
  }
  bool sawSnippet = false;
  for (const Diagnostic& d : res.diagnostics) {
    if (d.line != 1 || d.snippet.empty()) { continue; }
    sawSnippet = true;
    EXPECT_LE(d.snippet.size(), 104u);
    EXPECT_EQ(d.snippet.rfind("..."), d.snippet.size() - 3);
  }
  EXPECT_TRUE(sawSnippet);
}

// Excel 셀 한도(32,767자)를 넘는 이름·주석은 코드 22 대신 원인을 알린다.
TEST(DiagScale, OverlongCellFailsWithClearMessage) {
  const fs::path dir = fs::temp_directory_path() / "vpe_diag_longcell";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path src = dir / "longname.v";
  std::string body = "module m(input " + std::string(40000, 'a') + ");\n";
  body += "endmodule\n";
  writeAllBytes(src.string(), body);
  ExtractConfig cfg;
  cfg.inputFiles = {src.string()};
  SlangFrontend fe;
  ExtractResult res = analyzeInputs(cfg, fe, tempBaseDir());
  if (res.parserVersion.find("미연결") != std::string::npos) {
    GTEST_SKIP() << "slang 미연결 빌드";
  }
  std::string err;
  const bool ok = saveExtractOutputs(cfg, res, nowStamp(), err);
  EXPECT_FALSE(ok);
  EXPECT_NE(err.find("32,767"), std::string::npos) << err;
  fs::remove_all(dir);
}
