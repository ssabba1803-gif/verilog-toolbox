#include "SourceSnapshot.h"
#include <cctype>
#include <string>

namespace vpe {
namespace {
bool identChar(char c) {
  const unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) || c == '_' || c == '$';
}
void addWord(const std::string& clean, const char* kw, size_t len, size_t i,
             std::vector<size_t>& out) {
  if (clean.compare(i, len, kw) != 0) { return; }
  if (i > 0 && identChar(clean[i - 1])) { return; }
  if (i + len < clean.size() && identChar(clean[i + len])) { return; }
  out.push_back(i);
}
}  // namespace

void buildScanIndex(SourceSnapshot& snap) {
  const std::string& s = snap.clean;
  for (size_t i = 0; i < s.size(); ++i) {
    const char c = s[i];
    if (c == ';') { snap.semiPos.push_back(i); continue; }
    if (c == ')') { snap.rparenPos.push_back(i); continue; }
    if (c == 'm') { addWord(s, "module", 6, i, snap.modulePos); continue; }
    if (c == 'i') {
      addWord(s, "input", 5, i, snap.declPos);
      addWord(s, "inout", 5, i, snap.declPos);
      continue;
    }
    if (c == 'o') { addWord(s, "output", 6, i, snap.declPos); continue; }
    if (c == 'r') { addWord(s, "ref", 3, i, snap.declPos); }
  }
}
}  // namespace vpe
