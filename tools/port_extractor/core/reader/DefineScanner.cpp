#include "DefineScanner.h"
#include <cctype>
#include "DefineSkip.h"

namespace vpe {
namespace {
bool identChar(char c) {
  return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

std::string trim(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) { ++a; }
  while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) { --b; }
  return s.substr(a, b - a);
}

std::string stripLineComment(const std::string& s) {
  bool instr = false;
  for (size_t i = 0; i < s.size(); ++i) {
    if (s[i] == '"') { instr = !instr; continue; }
    if (!instr && s[i] == '/' && i + 1 < s.size() && s[i + 1] == '/') {
      return s.substr(0, i);
    }
  }
  return s;
}
}  // namespace

std::vector<DefineRef> scanDefines(const std::string& text) {
  std::vector<DefineRef> out;
  size_t i = 0;
  int line = 1;
  while (i < text.size()) {
    if (text[i] == '\n') { ++line; ++i; continue; }
    if (text.compare(i, 2, "//") == 0) {
      const size_t nl = text.find('\n', i);
      i = nl == std::string::npos ? text.size() : nl + 1;
      ++line;
      continue;
    }
    if (text.compare(i, 2, "/*") == 0) {
      defskip::skipBlockComment(text, i, line);
      continue;
    }
    if (text[i] == '"') { defskip::skipString(text, i); continue; }
    if (text[i] != '`') { ++i; continue; }
    const size_t tick = i;
    size_t j = i + 1;
    const size_t st = j;
    while (j < text.size() && identChar(text[j])) { ++j; }
    if (text.compare(st, j - st, "define") != 0) { i = j; continue; }
    while (j < text.size() && (text[j] == ' ' || text[j] == '\t')) { ++j; }
    const size_t ns = j;
    while (j < text.size() && identChar(text[j])) { ++j; }
    DefineRef d;
    d.name = text.substr(ns, j - ns);
    const size_t vs = j;
    while (j < text.size() && text[j] != '\n') { ++j; }
    d.value = trim(stripLineComment(text.substr(vs, j - vs)));
    d.line = line;
    line += static_cast<int>(defskip::newlinesIn(text, tick, j));
    i = j;
    if (!d.name.empty()) { out.push_back(d); }
  }
  return out;
}
}  // namespace vpe
