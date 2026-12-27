#include "FilelistLines.h"
#include <cctype>

namespace hv {

std::string stripFilelistComments(const std::string& text) {
  std::string out;
  bool block = false;
  bool quote = false;
  char qc = '\0';
  for (size_t i = 0; i < text.size(); i++) {
    const char c = text[i];
    const char n = (i + 1 < text.size()) ? text[i + 1] : '\0';
    if (block && c == '*' && n == '/') {
      block = false;
      i++;
      continue;
    }
    if (block) { continue; }
    if (quote && c == qc) {
      quote = false;
      out += c;
      continue;
    }
    if (quote) {
      out += c;
      continue;
    }
    if (c == '"' || c == '\'') {
      quote = true;
      qc = c;
      out += c;
      continue;
    }
    if (c == '/' && n == '*') {
      block = true;
      i++;
      continue;
    }
    if (c == '/' && n == '/') {
      while (i + 1 < text.size() && text[i + 1] != '\n') { i++; }
      continue;
    }
    if (c == '#') {
      while (i + 1 < text.size() && text[i + 1] != '\n') { i++; }
      continue;
    }
    out += c;
  }
  return out;
}

std::vector<std::string> splitFilelistTokens(const std::string& line) {
  std::vector<std::string> out;
  std::string cur;
  bool inQuote = false;
  char qc = '\0';
  for (size_t i = 0; i < line.size(); i++) {
    const char c = line[i];
    if (inQuote && c == qc) {
      inQuote = false;
      continue;
    }
    if (inQuote) {
      cur += c;
      continue;
    }
    if (c == '"' || c == '\'') {
      inQuote = true;
      qc = c;
      continue;
    }
    if (std::isspace(static_cast<unsigned char>(c)) && !cur.empty()) {
      out.push_back(cur);
      cur.clear();
      continue;
    }
    if (std::isspace(static_cast<unsigned char>(c))) { continue; }
    cur += c;
  }
  if (!cur.empty()) { out.push_back(cur); }
  return out;
}

}  // namespace hv
