#include "SlangFrontend.h"
#include "SlangInternal.h"
#include <exception>

#ifdef VPE_HAS_SLANG
#include <slang/driver/Driver.h>
#include <slang/util/VersionInfo.h>
#endif

namespace vpe {
#ifdef VPE_HAS_SLANG
namespace {
void applyOptions(const FrontendOptions& opts, slang::driver::Driver& d) {
  // 1) UTF-8로 통일한 소스, 자동으로 찾은 `include 폴더, 사용자 define만 넘긴다.
  for (const std::string& f : opts.utf8Files) {
    d.sourceLoader.addFiles(f);
  }
  for (const std::string& dir : opts.includeDirs) {
    d.sourceManager.addUserDirectories(dir);
  }
  for (const auto& kv : opts.defines) {
    const std::string def =
        kv.second.empty() ? kv.first : kv.first + "=" + kv.second;
    d.options.defines.push_back(def);
  }
}

std::string versionText() {
  using slang::VersionInfo;
  return "slang " + std::to_string(VersionInfo::getMajor()) + "." +
         std::to_string(VersionInfo::getMinor()) + "." +
         std::to_string(VersionInfo::getPatch());
}
}  // namespace

FrontendResult SlangFrontend::run(const FrontendOptions& opts) {
  FrontendResult res;
  res.slangLinked = true;
  res.parserVersion = versionText();
  slang::driver::Driver driver;
  driver.addStandardArgs();
  // slang v9.0 LanguageVersion에는 1364-2005가 없고 1800-2017/1800-2023만
  // 있다. Verilog-2005 전용 제한은 VerilogPreflight가 담당하므로 파서는
  // v1800_2017을 사용한다.
  driver.languageVersion = slang::LanguageVersion::v1800_2017;
  applyOptions(opts, driver);
  // 라이브러리 내부 예외로 앱이 종료되지 않게 여기서 멈춘다.
  try {
    if (!driver.parseAllSources()) {
      res.fatalError = "Verilog 소스 파일을 읽지 못했습니다.";
      return res;
    }
    auto compilation = driver.createCompilation();
    if (compilation == nullptr) {
      res.fatalError = "Verilog 문법 분석을 시작하지 못했습니다.";
      return res;
    }
    // 2) 모듈·포트·진단을 중립 구조체로 옮긴다.
    collectFromCompilation(*compilation, res);
  } catch (const std::exception&) {
    res.fatalError = "Verilog 문법 분석 중 예상치 못한 오류가 발생했습니다.";
    return res;
  }
  res.ok = res.fatalError.empty();
  return res;
}
#else
FrontendResult SlangFrontend::run(const FrontendOptions& opts) {
  (void)opts;
  FrontendResult res;
  res.slangLinked = false;
  res.parserVersion = "slang (미연결)";
  res.fatalError =
      "Verilog 문법 분석 엔진이 포함되지 않은 빌드입니다. "
      "정식 배포본으로 다시 설치하세요.";
  RawDiagnostic d;
  d.code = "vpe-no-slang";
  d.message = res.fatalError;
  res.diagnostics.push_back(d);
  return res;
}
#endif
}  // namespace vpe
