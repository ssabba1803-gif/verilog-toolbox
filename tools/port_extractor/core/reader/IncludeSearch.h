#pragma once
#include <map>
#include <string>
#include <vector>
#include "IncludeScanner.h"

namespace vpe {
struct IncludeResolution {
  std::vector<std::string> dirs;                  // 절대 include 폴더
  std::vector<IncludeRef> missing;                // 끝내 못 찾은 include
  std::vector<std::string> headerFiles;           // 해석된 헤더 원본 경로
  std::map<std::string, std::string> headerTexts; // 경로 -> UTF-8 정규화 텍스트
};

// 입력 파일의 폴더, 상위 1~2단계, 흔한 헤더 하위 폴더(include/inc/hdr/...)와
// 폴더 일괄 추출에서 넘어온 extraDirs를 합쳐 실제로 있는 폴더만 돌려준다.
std::vector<std::string> buildIncludeDirs(const std::string& primaryPath,
    const std::vector<std::string>& extraDirs);

// `include를 재귀로 따라가 해석하고, 못 찾은 include는 missing에 모은다.
IncludeResolution resolveIncludes(const std::string& primaryPath,
    const std::string& primaryText,
    const std::vector<std::string>& extraDirs);

// 빈 헤더(stub)로 안전하게 만들 수 있는지(절대경로·상위 탈출 거부).
bool safeIncludeName(const std::string& name);
std::string normalizeIncludeName(const std::string& name);
}  // namespace vpe
