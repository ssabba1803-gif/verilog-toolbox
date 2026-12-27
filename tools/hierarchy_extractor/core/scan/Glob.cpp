#include "Glob.h"
#include <algorithm>

namespace hv {
namespace {
bool hasWildcard(const std::string& s) {
  return s.find('*') != std::string::npos ||
         s.find('?') != std::string::npos;
}

bool segmentHit(const std::string& relPath, const std::string& pat) {
  size_t start = 0;
  while (start <= relPath.size()) {
    size_t end = relPath.find('/', start);
    if (end == std::string::npos) { end = relPath.size(); }
    if (relPath.substr(start, end - start) == pat) { return true; }
    start = end + 1;
  }
  return false;
}

bool patternHits(const std::string& relPath, const std::string& rawPat) {
  std::string pat = rawPat;
  while (!pat.empty() && pat.back() == '/') { pat.pop_back(); }
  if (pat.empty()) { return false; }
  if (!hasWildcard(pat)) {
    const bool exact = relPath == pat ||
        relPath.rfind(pat + "/", 0) == 0 || segmentHit(relPath, pat);
    return exact;
  }
  if (globMatch(pat, relPath)) { return true; }
  size_t pos = relPath.find_last_of('/');
  if (pos == std::string::npos) { return false; }
  return globMatch(pat, relPath.substr(pos + 1));
}
}  // namespace

bool globMatch(const std::string& pat, const std::string& text) {
  size_t p = 0;
  size_t s = 0;
  size_t star = std::string::npos;
  size_t mark = 0;
  while (s < text.size()) {
    if (p < pat.size() && (pat[p] == '?' || pat[p] == text[s])) {
      p++;
      s++;
      continue;
    }
    if (p < pat.size() && pat[p] == '*') {
      star = p++;
      mark = s;
      continue;
    }
    if (star == std::string::npos) { return false; }
    p = star + 1;
    s = ++mark;
  }
  while (p < pat.size() && pat[p] == '*') { p++; }
  return p == pat.size();
}

bool isExcluded(const std::string& relPath,
                const std::vector<std::string>& patterns) {
  for (const std::string& pat : patterns) {
    if (patternHits(relPath, pat)) { return true; }
  }
  return false;
}

}  // namespace hv
