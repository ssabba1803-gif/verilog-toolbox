#include "TopLinkConcat.h"
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <string>
#include <vector>
#include "VerilogLiteral.h"
#include <QString>

namespace vpe {
namespace topconcat {
namespace {
std::string trimText(const std::string& s) {
  size_t a = 0, b = s.size();
  while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) { ++a; }
  while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) { --b; }
  return s.substr(a, b - a);
}

int toInt(const std::string& s) {
  return static_cast<int>(std::strtol(s.c_str(), nullptr, 10));
}

bool singleBit(const std::string& in, std::string& bits, int& width) {
  if (!lex::allDigits(in)) { return false; }
  width = 1;
  bits = "[" + in + "]";
  return true;
}
}  // namespace

bool looksLikeConcat(const std::string& raw) {
  const std::string t = trimText(raw);
  return t.size() >= 2 && t.front() == '{' && t.back() == '}';
}

bool hasBalancedBraces(const std::string& text) {
  int depth = 0;
  for (char c : text) {
    if (c == '{') { ++depth; }
    if (c == '}') { --depth; }
    if (depth < 0) { return false; }
  }
  return depth == 0;
}

std::vector<std::string> splitItems(const std::string& raw) {
  std::vector<std::string> out;
  const std::string t = trimText(raw);
  if (t.size() < 2) { return out; }
  const std::string inner = t.substr(1, t.size() - 2);
  int depth = 0;
  std::string cur;
  for (char c : inner) {
    if (c == '{' || c == '[' || c == '(') { ++depth; }
    if (c == '}' || c == ']' || c == ')') { --depth; }
    if (c == ',' && depth == 0) {
      out.push_back(trimText(cur));
      cur.clear();
      continue;
    }
    cur.push_back(c);
  }
  if (!trimText(cur).empty()) { out.push_back(trimText(cur)); }
  return out;
}

namespace lex {

bool allDigits(const std::string& s) {
  if (s.empty()) { return false; }
  for (char c : s) {
    if (!std::isdigit(static_cast<unsigned char>(c))) { return false; }
  }
  return true;
}

bool isIdent(const std::string& s) {
  if (s.empty()) { return false; }
  const unsigned char h = static_cast<unsigned char>(s[0]);
  if (!(std::isalpha(h) || s[0] == '_')) { return false; }
  for (size_t i = 1; i < s.size(); ++i) {
    const unsigned char u = static_cast<unsigned char>(s[i]);
    if (!(std::isalnum(u) || s[i] == '_' || s[i] == '$')) { return false; }
  }
  return true;
}

bool sliceWidth(const std::string& text, std::string& bits, int& width) {
  if (text.size() < 3 || text.front() != '[' || text.back() != ']') {
    return false;
  }
  const std::string in = text.substr(1, text.size() - 2);
  const size_t c = in.find(':');
  if (c == std::string::npos) { return singleBit(in, bits, width); }
  const std::string a = in.substr(0, c);
  const std::string b = in.substr(c + 1);
  if (!allDigits(a) || !allDigits(b)) { return false; }
  const int x = toInt(a);
  const int y = toInt(b);
  const int hi = x >= y ? x : y;
  const int lo = x >= y ? y : x;
  width = hi - lo + 1;
  bits = "[" + std::to_string(hi) + ":" + std::to_string(lo) + "]";
  return true;
}

bool sizedLiteral(const std::string& s, int& width) {
  const toolbox::LiteralBits b =
      toolbox::verilogLiteralBits(QString::fromStdString(s));
  if (!b.ok || !b.sized || b.width <= 0) { return false; }
  width = b.width;
  return true;
}

}  // namespace lex

bool isSlicedIdent(const std::string& raw) {
  const size_t br = raw.find('[');
  if (br == 0 || br == std::string::npos || raw.back() != ']') {
    return false;
  }
  return lex::isIdent(raw.substr(0, br));
}

ParsedItem sliceItem(const std::string& raw, size_t br,
                     const DeclMap& decls) {
  ParsedItem out;
  out.name = raw;
  const std::string id = raw.substr(0, br);
  if (!lex::sliceWidth(raw.substr(br), out.netBits, out.width)) {
    out.kind = "skip";
    out.type = "skip";
    out.warning = "비트 범위를 해석할 수 없음: " + raw;
    out.hint = "이 항목은 분해하지 않고 경고만 남깁니다";
    return out;
  }
  out.kind = "signal";
  out.name = id;
  out.widthKnown = true;
  out.source = "명시";
  const auto it = decls.find(id);
  out.type = (it != decls.end() && !it->second.type.empty())
      ? it->second.type : "wire";
  return out;
}

}  // namespace topconcat
}  // namespace vpe
