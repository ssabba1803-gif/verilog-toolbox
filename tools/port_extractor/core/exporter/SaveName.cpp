#include "SaveName.h"
#include <cstddef>
#include <string>
#include "SheetNames.h"

namespace vpe {
std::string sanitizeFileStem(const std::string& raw) {
  std::string out;
  for (char c : raw) {
    const bool bad = c == '\\' || c == '/' || c == ':' || c == '*' ||
                     c == '?' || c == '"' || c == '<' || c == '>' || c == '|';
    out.push_back(bad ? '_' : c);
  }
  return out;
}

std::string topInstanceStem(const ExtractResult& result) {
  for (const ModuleTopLink& link : result.topLinks) {
    if (link.instances.empty()) { continue; }
    int idx = link.selected;
    if (idx < 0 || idx >= static_cast<int>(link.instances.size())) {
      idx = 0;
    }
    const TopInstanceLink& inst = link.instances[static_cast<size_t>(idx)];
    const std::string stem = sanitizeFileStem(inst.path);
    if (!stem.empty()) { return stem; }
  }
  return "";
}

std::string saveBaseName(const ExtractResult& result) {
  const std::string top = topInstanceStem(result);
  if (!top.empty()) { return top; }
  return outputBaseName(result.inputFile);
}
}  // namespace vpe
