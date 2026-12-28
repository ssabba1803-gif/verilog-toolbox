#include <string>
#include "../parser/TopLinkAnalyzer.h"
#include "../parser/TopLinkApply.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
// 선택한 Top 파일이 있으면 각 모듈의 인스턴스 연결을 포트에 채운다.
// Top 쪽 문제는 경고로만 남기고 서브 모듈 포트 목록은 그대로 둔다.
void applyTopIntegration(const ExtractConfig& cfg, const PreparedInputs& prep,
                         ExtractResult& res, const std::string& tempRoot) {
  res.topLinks.clear();
  if (cfg.topFile.empty() || res.modules.empty()) { return; }
  const TopAnalysis analysis =
      analyzeTopLinks(cfg, prep, res.modules, tempRoot);
  res.topLinks = analysis.links;
  for (const Diagnostic& d : analysis.diagnostics) {
    res.diagnostics.push_back(d);
  }
  selectAndApplyTop(res, cfg.topInstanceChoice);
}
}  // namespace pipeline
}  // namespace vpe
