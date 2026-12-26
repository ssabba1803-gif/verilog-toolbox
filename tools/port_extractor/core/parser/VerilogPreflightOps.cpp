#include <cctype>
#include <cstring>
#include <string>
#include <vector>
#include "VerilogPreflight.h"

namespace vpe {
namespace {
bool startsWithAt(const std::string& s, size_t i, const char* p) {
  return s.compare(i, std::char_traits<char>::length(p), p) == 0;
}

const char* matchSvOperator(const std::string& s, size_t i) {
  static const char* three[] = {"<<<=", ">>>=", "<<=", ">>="};
  static const char* two[] = {"::", "'{", "++", "--", "+=", "-=", "*=",
      "/=", "%=", "&=", "|=", "^="};
  for (const char* op : three) {
    if (startsWithAt(s, i, op)) { return op; }
  }
  for (const char* op : two) {
    if (!startsWithAt(s, i, op)) { continue; }
    // 일반 시프트(<<, >>)는 Verilog-2001 연산자이므로 대입형만 막는다.
    return op;
  }
  return nullptr;
}

// 문장 끝의 후위 증감(i++, i--;)과 문장 시작의 전위 증감(for(...; ++i))만
// SV 증감 연산자다. a--b, a++b, ++a 는 Verilog-2005에서 +/- 두 개의 식이다.
bool svIncDec(const std::string& s, size_t i) {
  size_t p = i;
  while (p > 0 && std::isspace(static_cast<unsigned char>(s[p - 1]))) {
    --p;
  }
  size_t n = i + 2;
  while (n < s.size() && std::isspace(static_cast<unsigned char>(s[n]))) {
    ++n;
  }
  const char next = n < s.size() ? s[n] : '\0';
  if (p > 0 && (verilogIdentPart(s[p - 1]) ||
                std::strchr(")]}", s[p - 1]) != nullptr)) {
    return next == '\0' || std::strchr(";,)]}", next) != nullptr;
  }
  return (p == 0 || s[p - 1] == ';') &&
         (verilogIdentStart(next) || next == '(');
}

bool isUnsizedSvLiteral(const std::string& s, size_t i) {
  if (s[i] != '\'') { return false; }
  if (i + 1 >= s.size()) { return false; }
  const char n = s[i + 1];
  if (n != '0' && n != '1' && n != 'x' && n != 'X' && n != 'z' && n != 'Z') {
    return false;
  }
  if (i + 2 < s.size() && verilogIdentPart(s[i + 2])) { return false; }
  return true;
}
}  // namespace

void scanSvOperators(const std::string& clean,
                     std::vector<VerilogIssue>& out) {
  size_t i = 0;
  while (i < clean.size()) {
    if (clean[i] == '\'' && isUnsizedSvLiteral(clean, i)) {
      addIssueAt(clean, i,
          "SystemVerilog 전용 리터럴('0/'1 등)는 지원하지 않습니다", out);
      ++i;
      continue;
    }
    const char* op = matchSvOperator(clean, i);
    if (op == nullptr) { ++i; continue; }
    const bool incdec = (op[0] == '+' || op[0] == '-') && op[1] == op[0];
    if (incdec && !svIncDec(clean, i)) { i += 2; continue; }
    addIssueAt(clean, i,
        "SystemVerilog 전용 연산자 '" + std::string(op) +
            "' 는 지원하지 않습니다",
        out);
    i += std::char_traits<char>::length(op);
  }
}
}  // namespace vpe
