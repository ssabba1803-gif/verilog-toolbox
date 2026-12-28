#pragma once
#include <string>
#include <vector>
#include "TopLinkAnalyzer.h"
#include "TopLinkSlang.h"

namespace vpe {
// Top을 읽을 때 쓸 include 폴더(사용자 지정 + 서브 모듈 폴더·include).
std::vector<std::string> topExtraDirs(const ExtractConfig& cfg,
                                      const PreparedInputs& prep);
// Top 읽기 단계(prepareInputs)의 진단을 경고로 바꿔 담는다.
void copyPrepWarnings(const PreparedInputs& topPrep, TopAnalysis& out);
// 준비한 Top 파일과 서브 모듈 파일을 합쳐 slang 요청을 만든다.
TopSlangRequest buildTopRequest(const ExtractConfig& cfg,
                                const PreparedInputs& prep,
                                const PreparedInputs& topPrep,
                                const std::vector<std::string>& targets);
// slang 결과를 링크·경고로 옮기고, 인스턴스가 없는 모듈도 알린다.
void mergeTopOutcome(const TopSlangOutcome& sl, const ExtractConfig& cfg,
                     const std::vector<std::string>& targets,
                     TopAnalysis& out);
// 원문 텍스트에서 line(1부터) 줄을 잘라 진단 코드 줄(snippet)에 채운다.
void fillSnippet(Diagnostic& d, const std::string& text);
}  // namespace vpe
