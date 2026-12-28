#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/Diagnostic.h"
#include "../types/TopLinkTypes.h"
#include "Frontend.h"

namespace vpe {
// slang에 넘길 Top + 서브 모듈 컴파일 요청.
struct TopSlangRequest {
  FrontendOptions opts;                   // 파일·include 폴더·define
  std::vector<std::string> targets;       // 연결을 찾을 서브 모듈 이름
  std::vector<std::string> topOrigFiles;  // Top 원본 + Top이 include한 헤더
  std::map<std::string, std::string> fileToOrig;  // slang 경로 -> 원본 경로
  std::string topText;                    // Top 파일 정규화 원문(코드 줄 표시)
};

struct TopSlangOutcome {
  bool slangLinked = false;
  std::string parserVersion;
  std::string fatalError;
  std::vector<ModuleTopLink> links;  // targets와 같은 순서
  std::vector<Diagnostic> diagnostics;  // Top 쪽 진단(경고로 변환됨)
};

// Top + 서브 모듈을 함께 slang으로 해석해 targets의 직접 인스턴스
// 포트 연결(Top Net Name / Top Type)을 모은다.
TopSlangOutcome collectTopLinks(const TopSlangRequest& req);
}  // namespace vpe
