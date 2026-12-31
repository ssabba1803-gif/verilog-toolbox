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

bool splitFilelistTokens(const std::string& line, std::size_t maxTokens,
                         std::vector<std::string>& out) {
  out.clear();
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
    if (std::isspace(static_cast<unsigned char>(c)) && cur.empty()) {
      continue;
    }
    if (!std::isspace(static_cast<unsigned char>(c))) {
      cur += c;
      continue;
    }
    // 상한을 넘는 토큰은 여기서 바로 중단하고 더 쌓지 않는다.
    if (out.size() >= maxTokens) { return false; }
    out.push_back(cur);
    cur.clear();
  }
  if (cur.empty()) { return true; }
  if (out.size() >= maxTokens) { return false; }
  out.push_back(cur);
  return true;
}

}  // namespace hv
