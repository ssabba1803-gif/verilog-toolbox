#include "TopLinkPrepare.h"
#include <cstddef>
#include <string>
#include <vector>
#include "../validator/DiagnosticMapper.h"

namespace vpe {
namespace {
void addTopWarning(TopAnalysis& out, const std::string& file, int line,
                   const std::string& code, const std::string& msg,
                   const std::string& hint) {
  Diagnostic d = makeDiag(Severity::Warning, "Top 연동", file, line, 0,
                          msg, hint);
  d.code = code;
  out.diagnostics.push_back(d);
}

void addNoInstanceWarning(const ExtractConfig& cfg,
                          const std::string& name, TopAnalysis& out) {
  addTopWarning(out, cfg.topFile, 0, "vpe-top-instance",
      "Top 파일에서 모듈 '" + name + "'의 인스턴스를 찾지 못했습니다",
      "Top 파일에 '" + name + " <인스턴스명> (...);' 형태로 직접 "
      "인스턴스했는지, 모듈 이름·대소문자가 같은지 확인하세요");
}
}  // namespace

void mergeTopOutcome(const TopSlangOutcome& sl, const ExtractConfig& cfg,
                     const std::vector<std::string>& targets,
                     TopAnalysis& out) {
  for (const Diagnostic& d : sl.diagnostics) {
    out.diagnostics.push_back(d);
  }
  if (!sl.slangLinked) {
    addTopWarning(out, cfg.topFile, 0, "vpe-top-noslang",
        "Verilog 문법 분석 엔진이 없어 Top 연동을 건너뛰었습니다",
        "정식 배포본으로 다시 설치하세요");
    return;
  }
  if (!sl.fatalError.empty()) {
    addTopWarning(out, cfg.topFile, 0, "vpe-top-parse", sl.fatalError,
        "Top 파일 문법을 확인한 뒤 다시 분석하세요");
  }
  for (size_t i = 0; i < out.links.size(); ++i) {
    if (i >= sl.links.size()) { continue; }
    out.links[i].instances = sl.links[i].instances;
    out.links[i].selected = 0;
  }
  if (!sl.fatalError.empty()) { return; }
  for (size_t i = 0; i < out.links.size(); ++i) {
    if (out.links[i].instances.empty() && i < targets.size()) {
      addNoInstanceWarning(cfg, targets[i], out);
    }
  }
}
}  // namespace vpe
