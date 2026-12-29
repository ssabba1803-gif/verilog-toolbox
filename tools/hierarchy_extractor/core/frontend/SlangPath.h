#pragma once
#include <string>
#include "SlangRun.h"
#ifdef HIER_HAS_SLANG
#include <slang/text/SourceManager.h>
#endif

namespace hv {
namespace slangstage {

bool lookupStagedPath(const std::string& stagedAbs, std::string& origAbs);
bool hasStagedPaths();
void clearStagedPaths();

// Windows에서 비ASCII 경로가 있으면 slang이 읽을 수 있도록 ASCII 임시 폴더에
// 복사한 입력을 돌려준다. 그 외 플랫폼/ASCII 경로는 입력을 그대로 둔다.
struct Stage {
  SlangInput input;
  std::string stagedRoot;  // 비어 있으면 비활성
  std::string error;       // 무대 준비 실패 사유(비어 있으면 정상)
  Stage() = default;
  Stage(const Stage&) = delete;
  Stage& operator=(const Stage&) = delete;
  Stage(Stage&& o) noexcept;
  Stage& operator=(Stage&& o) noexcept;
  ~Stage();
};

Stage stageForSlang(const SlangInput& in);

}  // namespace slangstage

#ifdef HIER_HAS_SLANG
// slang이 준 파일 이름을 원본 UTF-8 경로로 되돌려 rootDir 기준 상대 경로를
// 만든다. 무대(staging)를 거치지 않았으면 기존 방식 그대로 계산한다.
std::string slangRelFile(const slang::SourceManager& sm,
                         const slang::SourceLocation& loc,
                         const std::string& rootDir);
#endif

}  // namespace hv
