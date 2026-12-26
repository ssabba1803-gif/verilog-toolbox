#pragma once
#include <cctype>
#include <map>
#include <string>
#include <vector>
#include "../types/ChangeEntry.h"
#include "../types/ModuleInfo.h"
#include "../types/PreviousPort.h"

namespace vpe {
// 폭 텍스트 비교: 공백만 다른 식([ 7 : 0 ] 등)은 같은 폭으로 본다.
inline bool sameWidthText(const std::string& a, const std::string& b) {
  std::string ca;
  std::string cb;
  for (char c : a) {
    if (!std::isspace(static_cast<unsigned char>(c))) { ca.push_back(c); }
  }
  for (char c : b) {
    if (!std::isspace(static_cast<unsigned char>(c))) { cb.push_back(c); }
  }
  return ca == cb;
}

struct DiffOutput {
  std::vector<ChangeEntry> changes;
  std::map<std::string, std::string> keptDescriptions;
};

DiffOutput diffAgainstPrevious(
    const std::vector<PreviousPort>& previous,
    const std::vector<ModuleInfo>& now);
void applyKeptDescriptions(
    std::vector<ModuleInfo>& modules,
    const std::map<std::string, std::string>& kept);
}  // namespace vpe
