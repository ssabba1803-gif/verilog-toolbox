#pragma once
#include <string>
#include <vector>
#include "../reader/InputPreparer.h"
#include "../types/Diagnostic.h"
#include "../types/ExtractConfig.h"
#include "../types/ModuleInfo.h"
#include "../types/TopLinkTypes.h"

namespace vpe {
struct TopAnalysis {
  std::vector<ModuleTopLink> links;     // 추출 모듈과 같은 순서의 링크
  std::vector<Diagnostic> diagnostics;  // 비차단 경고만
};

// cfg.topFile을 읽어(prepareInputs 재사용: include 자동 탐색·Windows
// 한글 경로 무대) 각 모듈의 Top 인스턴스 연결을 모은다.
// 실패해도 예외 없이 경고 진단만 남기고 서브 모듈 포트 목록은 건드리지 않는다.
TopAnalysis analyzeTopLinks(const ExtractConfig& cfg,
                            const PreparedInputs& prep,
                            const std::vector<ModuleInfo>& modules,
                            const std::string& tempRoot);
}  // namespace vpe
