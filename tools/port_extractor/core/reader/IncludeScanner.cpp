#include "IncludeScanner.h"
#include <cctype>

namespace vpe {
namespace {
bool identCharInc(char c) {
  return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

void lineCol(const std::string& t, size_t pos, int& line, int& col) {
  line = 1;
  col = 1;
  for (size_t i = 0; i < pos && i < t.size(); ++i) {
    if (t[i] == '\n') { ++line; col = 1; } else { ++col; }
  }
}

bool readInclude(const std::string& t, size_t& i, IncludeRef& out) {
  while (i < t.size() && (t[i] == ' ' || t[i] == '\t')) { ++i; }
  if (i >= t.size() || (t[i] != '"' && t[i] != '<')) { return false; }
  const char close = t[i] == '"' ? '"' : '>';
  const size_t ns = i + 1;
  size_t k = ns;
  while (k < t.size() && t[k] != close && t[k] != '\n') { ++k; }
  if (k >= t.size() || t[k] != close) { return false; }
  out.name = t.substr(ns, k - ns);
  i = k + 1;
  return !out.name.empty();
}
}  // namespace

std::vector<IncludeRef> scanIncludes(const std::string& text) {
  std::vector<IncludeRef> out;
  size_t i = 0;
  bool lineComment = false;
  bool blockComment = false;
  while (i < text.size()) {
    if (lineComment) {
      lineComment = text[i] != '\n';
      ++i;
      continue;
    }
    if (blockComment) {
      const bool end = text.compare(i, 2, "*/") == 0;
      blockComment = !end;
      i += end ? 2 : 1;
      continue;
    }
    if (text.compare(i, 2, "//") == 0) {
      lineComment = true;
      i += 2;
      continue;
    }
    if (text.compare(i, 2, "/*") == 0) {
      blockComment = true;
      i += 2;
      continue;
    }
    if (text[i] == '"') {
      ++i;
      while (i < text.size() && text[i] != '"' && text[i] != '\n') {
        i += text[i] == '\\' ? 2 : 1;
      }
      ++i;
      continue;
    }
    if (text[i] != '`') { ++i; continue; }
    const size_t tick = i;
    ++i;
    const size_t st = i;
    while (i < text.size() && identCharInc(text[i])) { ++i; }
    if (text.compare(st, i - st, "include") != 0) { continue; }
    IncludeRef ref;
    if (!readInclude(text, i, ref)) { continue; }
    lineCol(text, tick, ref.line, ref.column);
    out.push_back(ref);
  }
  return out;
}
}  // namespace vpe
