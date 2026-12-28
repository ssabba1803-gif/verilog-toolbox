#include <cctype>
#include <cstdlib>
#include <string>
#include "TopLinkConcatLex.h"

namespace vpe {
namespace topconcat {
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

namespace {
int toInt(const std::string& s) {
  return static_cast<int>(std::strtol(s.c_str(), nullptr, 10));
}

bool singleBit(const std::string& in, std::string& bits, int& width) {
  if (!allDigits(in)) { return false; }
  width = 1;
  bits = "[" + in + "]";
  return true;
}
}  // namespace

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
  const size_t q = s.find('\'');
  if (q == std::string::npos || q == 0) { return false; }
  const std::string w = s.substr(0, q);
  if (!allDigits(w)) { return false; }
  const std::string rest = s.substr(q + 1);
  if (rest.empty()) { return false; }
  size_t i = (rest[0] == 's' || rest[0] == 'S') ? 1 : 0;
  if (i >= rest.size()) { return false; }
  const char base = rest[i];
  const bool ok = base == 'b' || base == 'B' || base == 'o' ||
                  base == 'O' || base == 'd' || base == 'D' ||
                  base == 'h' || base == 'H';
  if (!ok) { return false; }
  width = toInt(w);
  return width > 0;
}

}  // namespace lex
}  // namespace topconcat
}  // namespace vpe
