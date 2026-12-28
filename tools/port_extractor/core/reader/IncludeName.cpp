#include "IncludeSearch.h"

namespace vpe {
std::string normalizeIncludeName(const std::string& name) {
  std::string out;
  for (char c : name) { out.push_back(c == '\\' ? '/' : c); }
  return out;
}

bool safeIncludeName(const std::string& name) {
  const std::string n = normalizeIncludeName(name);
  if (n.empty() || n[0] == '/' || n.find(':') != std::string::npos) {
    return false;
  }
  size_t a = 0;
  while (a <= n.size()) {
    const size_t b = n.find('/', a);
    const std::string seg =
        n.substr(a, b == std::string::npos ? std::string::npos : b - a);
    if (seg == ".." || seg == ".") { return false; }
    if (b == std::string::npos) { break; }
    a = b + 1;
  }
  return true;
}
}  // namespace vpe
