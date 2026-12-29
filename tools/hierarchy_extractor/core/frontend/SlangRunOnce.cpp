#include "SlangRunOnce.h"
#include "SlangCompile.h"
#include "SlangPath.h"
#include "SlangPhase.h"
#include <memory>
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/CompilationUnitSymbols.h>
#include <slang/driver/Driver.h>
#include <slang/util/VersionInfo.h>

namespace hv {

RunOnceResult runSlangOnce(const SlangInput& in,
                           const std::string& wantTop, bool forceTop,
                           const ExtractCallbacks* cb) {
  RunOnceResult res;
  if (slangCancelled(cb)) {
    res.cancelled = true;
    return res;
  }
  if (in.sourceFiles.empty()) {
    res.fatalError = "읽을 소스 파일이 없습니다.";
    return res;
  }
  // Windows의 비ASCII 경로라면 slang이 읽을 ASCII 임시 무대를 거친다.
  slangstage::Stage stage = slangstage::stageForSlang(in);
  if (!stage.error.empty()) {
    res.fatalError = stage.error;
    return res;
  }
  const SlangInput& src = stage.input;
  slang::driver::Driver driver;
  driver.addStandardArgs();
  driver.languageVersion = slang::LanguageVersion::v1800_2017;
  driver.sourceLoader.addSeparateUnit(
      src.sourceFiles, src.includeDirs, src.defines, "");
  if (forceTop) { driver.options.topModules = {wantTop}; }
  slangPhase(cb, ProgressStage::Parse, "소스 읽기·문법 분석 중");
  if (!driver.parseAllSources()) {
    res.fatalError = "Verilog 파일을 읽지 못했습니다. 경로와 문법을 확인하세요.";
    return res;
  }
  if (slangCancelled(cb)) {
    res.cancelled = true;
    return res;
  }
  slangPhase(cb, ProgressStage::Parse, "회로 정교화(Elaboration) 중");
  std::unique_ptr<slang::ast::Compilation> comp = driver.createCompilation();
  if (!comp) {
    res.fatalError = "Verilog 문법 분석을 시작하지 못했습니다.";
    return res;
  }
  collectCompilation(*comp, in, wantTop, forceTop, res, cb);
  return res;
}

}  // namespace hv
#else
namespace hv {

RunOnceResult runSlangOnce(const SlangInput&, const std::string&, bool,
                           const ExtractCallbacks*) {
  RunOnceResult res;
  res.fatalError =
      "slang 파서가 없는 빌드입니다 (third_party/slang 미반입).";
  return res;
}

}  // namespace hv
#endif
