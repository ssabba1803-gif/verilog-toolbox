#include "DefineSkip.h"

namespace vpe {
namespace defskip {
size_t newlinesIn(const std::string& t, size_t a, size_t b) {
  size_t n = 0;
  for (size_t i = a; i < b && i < t.size(); ++i) {
    if (t[i] == '\n') { ++n; }
  }
  return n;
}

void skipString(const std::string& t, size_t& i) {
  ++i;
  while (i < t.size() && t[i] != '"' && t[i] != '\n') {
    if (t[i] == '\\' && i + 1 < t.size()) { ++i; }
    ++i;
  }
  ++i;
}

void skipBlockComment(const std::string& t, size_t& i, int& line) {
  const size_t end = t.find("*/", i + 2);
  if (end == std::string::npos) {
    line += static_cast<int>(newlinesIn(t, i, t.size()));
    i = t.size();
    return;
  }
  line += static_cast<int>(newlinesIn(t, i, end));
  i = end + 2;
}
}  // namespace defskip
}  // namespace vpe
