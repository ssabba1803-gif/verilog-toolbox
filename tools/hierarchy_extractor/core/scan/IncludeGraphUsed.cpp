#include "IncludeGraph.h"
#include <set>

namespace hv {

std::vector<std::string> collectUsedHeaders(
    const std::vector<std::string>& usedSourceAbs,
    const std::vector<std::string>& includeDirs) {
  std::set<std::string> seen;
  std::vector<std::string> queue = usedSourceAbs;
  size_t head = 0;
  while (head < queue.size()) {
    const std::string cur = queue[head++];
    for (const std::string& name : findIncludeNames(cur)) {
      const std::string resolved =
          resolveIncludePath(name, cur, includeDirs);
      if (resolved.empty()) { continue; }
      if (!seen.insert(resolved).second) { continue; }
      queue.push_back(resolved);
    }
  }
  return std::vector<std::string>(seen.begin(), seen.end());
}

}  // namespace hv
