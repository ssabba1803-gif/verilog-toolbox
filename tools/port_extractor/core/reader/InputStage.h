#pragma once
#include <map>
#include <string>
#include <vector>

namespace vpe {
struct StageOutput {
  bool staged = false;
  std::string srcFile;
  std::vector<std::string> includeDirs;
  std::map<std::string, std::string> stagedToOrig;
};

// Windows에서만 비ASCII 경로를 판별한다. 다른 OS는 항상 ASCII(무대 불필요)로 본다.
bool asciiPath(const std::string& path);
bool anyNonAscii(const std::vector<std::string>& paths);
// Windows에서 임시 폴더가 한글이면 8.3 짧은 경로로 바꿔 ASCII 임시 폴더를 찾는다.
std::string asciiTempBase(const std::string& fallback);

// Windows에서 slang이 비ASCII 경로를 못 여는 문제를 피하려고 소스·헤더를
// stageRoot 아래 ASCII 폴더(s/, i0/, i1/ ...)에 복사한다. 비Windows는 그대로.
StageOutput stageForSlang(const std::string& stageRoot,
    const std::string& primaryOrig, const std::string& primaryText,
    const std::vector<std::string>& includeDirs,
    const std::map<std::string, std::string>& headerTexts);
}  // namespace vpe
