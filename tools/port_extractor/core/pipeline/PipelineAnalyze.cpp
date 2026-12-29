#include "../file_guard/TimeStamp.h"
#include "../validator/DiagnosticMapper.h"
#include "../validator/PortDiagPolicy.h"
#include "../validator/StructureValidator.h"
#include "ExtractPipeline.h"
#include "PipelineFpga.h"
#include "PipelineInternal.h"
#include "../parser/MacroScan.h"
namespace vpe {
using namespace pipeline;
namespace {
void notify(const ProgressFn& fn, int step, const char* state) {
  if (!fn) { return; }
  fn(step, state);
}
void endEarly(const PreparedInputs& prep, ExtractResult& res, int step,
              bool error, const ProgressFn& progress) {
  enrichDiagnostics(prep, res);
  notify(progress, step, error ? "error" : "done");
  cleanupPrepared(prep);
  finishStatus(res);
}
}  // namespace
ExtractResult analyzeInputs(const ExtractConfig& cfg, Frontend& frontend,
                            const std::string& tempBase,
                            const ProgressFn& progress) {
  ExtractResult res;
  res.inputFile = cfg.inputFiles.empty() ? "" : cfg.inputFiles[0];
  res.generatedAt = nowDisplay();
  for (const auto& kv : cfg.parameterOverrides) {
    res.recomputedValues[kv.first] = kv.second;
  }
  // 1) 입력 파일·헤더 읽기(CP949/UTF-8 BOM 정규화, `include 자동 탐색)
  notify(progress, 0, "progress");
  PreparedInputs prep = prepareInputs(cfg, tempBase);
  for (const Diagnostic& d : prep.diagnostics) { res.diagnostics.push_back(d); }
  for (const SourceText& st : prep.sources) {
    validateSourceText(st.path, st.text, res.diagnostics);
  }
  if (!prep.ok || hasErrors(res)) {
    endEarly(prep, res, 0, true, progress);
    return res;
  }
  notify(progress, 0, "done");
  // 2) slang 전처리·파싱 (SystemVerilog-2017 구문까지 해석)
  notify(progress, 1, "progress");
  FrontendOptions fo;
  fo.utf8Files = prep.utf8Files;
  fo.defines = prep.defines;
  fo.includeDirs = prep.includeDirs;
  FrontendResult fr = frontend.run(fo);
  res.parserVersion = fr.parserVersion;
  for (const RawDiagnostic& rd : fr.diagnostics) {
    if (isPortIrrelevantSlangDiag(rd)) { continue; }
    res.diagnostics.push_back(mapSlangDiagnostic(rd));
  }
  if (!fr.fatalError.empty() && !hasErrors(res)) {
    addError(res, "파싱", res.inputFile, fr.fatalError,
             "입력한 파일이 Verilog 소스인지, 인코딩이 정상인지 확인하세요",
             "vpe-fatal");
  }
  // 하위 모듈 진단은 경고로, 매크로·include·폭 미확정 오류도 경고로 낮춘다.
  filterSubmoduleDiagnostics(prep, keepModuleNames(cfg, fr), res);
  softenParseErrors(prep, fr, res);
  if (fr.modules.empty() && !hasErrors(res)) {
    addError(res, "파싱", res.inputFile,
             "module 선언을 찾지 못했습니다",
             "파일에 module 이름(...); ... endmodule 이 있는지 확인하세요",
             "vpe-no-module");
  }
  if (hasErrors(res)) {
    endEarly(prep, res, 1, true, progress);
    return res;
  }
  notify(progress, 1, "done");
  // 3) 최상위 모듈 선택 → 포트 추출 → 검증 → 이전 결과 비교
  notify(progress, 2, "progress");
  extractSelectedPorts(cfg, prep, fr, res);
  applyUseFpgaModulePass(prep, frontend, res);
  applyTopIntegration(cfg, prep, res, tempBase);
  addMacroWarnings(prep, res.diagnostics);
  enrichDiagnostics(prep, res);
  cleanupPrepared(prep);
  finishStatus(res);
  if (res.status == "error") {
    notify(progress, 2, res.needsModuleChoice ? "warning" : "error");
    return res;
  }
  notify(progress, 2, "done");
  notify(progress, 3, "done");
  notify(progress, 4, "done");
  return res;
}
}  // namespace vpe
