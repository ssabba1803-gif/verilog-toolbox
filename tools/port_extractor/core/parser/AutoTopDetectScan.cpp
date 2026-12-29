#include "AutoTopDetectInternal.h"
#include <cctype>
#include <filesystem>
#include <string>
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace autotop {
namespace {
bool isWordChar(char c) {
  const unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) != 0 || c == '_' || c == '$';
}

// 문자열 리터럴을 그 자리에서 공백으로 덮고 끝 인덱스까지 넘긴다.
void blankString(const std::string& s, size_t& i, std::string& out) {
  out += '"';
  ++i;
  while (i < s.size() && s[i] != '\n') {
    if (s[i] == '\\' && i + 1 < s.size()) {
      out += "  ";
      i += 2;
      continue;
    }
    if (s[i] == '"') { out += '"'; ++i; return; }
    out += ' ';
    ++i;
  }
  if (i < s.size() && s[i] == '\n') { out += '\n'; ++i; }
}

// 주석과 문자열 리터럴 내용을 지운 사본을 만든다. 문자열 안의
// "module ..." 이나 "//" 같은 글자가 정의·인스턴스로 오인되지 않게 한다.
std::string stripComments(const std::string& s) {
  std::string out;
  out.reserve(s.size());
  size_t i = 0;
  while (i < s.size()) {
    if (s[i] == '"') {
      blankString(s, i, out);
      continue;
    }
    if (s.compare(i, 2, "//") == 0) {
      while (i < s.size() && s[i] != '\n') { ++i; }
      out += i < s.size() ? "\n" : "";
      ++i;
      continue;
    }
    if (s.compare(i, 2, "/*") == 0) {
      const size_t e = s.find("*/", i + 2);
      i = e == std::string::npos ? s.size() : e + 2;
      out += ' ';
      continue;
    }
    out += s[i];
    ++i;
  }
  return out;
}

std::string prevWord(const std::string& s, size_t pos) {
  size_t e = pos;
  while (e > 0 && !isWordChar(s[e - 1])) { --e; }
  size_t b = e;
  while (b > 0 && isWordChar(s[b - 1])) { --b; }
  return s.substr(b, e - b);
}

size_t skipSpaces(const std::string& s, size_t i) {
  while (i < s.size() &&
         std::isspace(static_cast<unsigned char>(s[i])) != 0) {
    ++i;
  }
  return i;
}

// '#' 뒤 파라미터 목록 "(...)"을 건너뛴다.
size_t skipHashParams(const std::string& s, size_t i) {
  ++i;  // '#'
  i = skipSpaces(s, i);
  if (i >= s.size() || s[i] != '(') { return i; }
  int depth = 0;
  for (; i < s.size(); ++i) {
    if (s[i] == '(') { ++depth; }
    if (s[i] == ')') { --depth; }
    if (s[i] == ')' && depth == 0) { return i + 1; }
  }
  return i;
}

std::string lowerOf(const std::string& s) {
  std::string out;
  for (const char c : s) {
    out += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return out;
}
}  // namespace

ScanResult scanModuleUse(const std::string& raw, const std::string& mod) {
  ScanResult r;
  const std::string code = stripComments(raw);
  size_t p = 0;
  while ((p = code.find(mod, p)) != std::string::npos) {
    const size_t end = p + mod.size();
    const bool leftOk = p == 0 || !isWordChar(code[p - 1]);
    const bool rightOk = end >= code.size() || !isWordChar(code[end]);
    if (!leftOk || !rightOk) {
      p = end;
      continue;
    }
    const std::string prev = prevWord(code, p);
    if (prev == "module" || prev == "macromodule" || prev == "extern") {
      r.defines = true;
      return r;
    }
    size_t i = skipSpaces(code, end);
    if (i < code.size() && code[i] == '#') {
      i = skipSpaces(code, skipHashParams(code, i));
    }
    size_t b = i;
    while (i < code.size() && isWordChar(code[i])) { ++i; }
    if (i > b) {
      i = skipSpaces(code, i);
      r.instantiates = i < code.size() && code[i] == '(';
    }
    p = end;
  }
  return r;
}

bool isVerilogName(const std::string& path) {
  const std::string name =
      std::filesystem::path(pathFromUtf8(path)).filename().string();
  const size_t dot = name.find_last_of('.');
  if (dot == std::string::npos) { return false; }
  const std::string ext = lowerOf(name.substr(dot + 1));
  return ext == "v" || ext == "sv";
}

bool hasTopHint(const std::string& path) {
  const std::string name =
      std::filesystem::path(pathFromUtf8(path)).filename().string();
  return lowerOf(name).find("top") != std::string::npos;
}

}  // namespace autotop
}  // namespace vpe
