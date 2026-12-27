#include "SliceRange.h"
#include <cctype>

namespace sig {
namespace {

// 숫자 하나를 읽는다. 자리가 없거나 너무 크면(999999 초과) false.
bool readInt(const std::string& s, size_t& i, int& out) {
  size_t start = i;
  int v = 0;
  while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) {
    if (v > 99999) { return false; }
    v = v * 10 + (s[i] - '0');
    ++i;
  }
  if (i == start) { return false; }
  out = v;
  return true;
}

void skipSpaces(const std::string& s, size_t& i) {
  while (i < s.size() && s[i] == ' ') { ++i; }
}

}  // namespace

std::string trimText(const std::string& s) {
  const char* ws = " \t\r\n";
  size_t a = s.find_first_not_of(ws);
  if (a == std::string::npos) { return std::string(); }
  size_t b = s.find_last_not_of(ws);
  return s.substr(a, b - a + 1);
}

bool SliceRange::overlaps(const SliceRange& o) const {
  int lo = lsb > o.lsb ? lsb : o.lsb;
  int hi = msb < o.msb ? msb : o.msb;
  return lo <= hi;
}

bool SliceRange::covers(const SliceRange& o) const {
  return msb >= o.msb && lsb <= o.lsb;
}

std::string SliceRange::text() const {
  if (!present) { return std::string(); }
  return formatSlice(msb, lsb);
}

std::string formatSlice(int msb, int lsb) {
  if (msb == lsb) {
    return "[" + std::to_string(msb) + "]";
  }
  return "[" + std::to_string(msb) + ":" + std::to_string(lsb) + "]";
}

SliceRange parseSlice(const std::string& text) {
  SliceRange r;
  std::string s = trimText(text);
  if (s.empty()) { return r; }
  if (s.front() != '[' || s.back() != ']') { return r; }
  size_t i = 1;
  int a = 0;
  int b = 0;
  skipSpaces(s, i);
  if (!readInt(s, i, a)) { return r; }
  skipSpaces(s, i);
  bool hasColon = i < s.size() && s[i] == ':';
  b = a;
  i += hasColon ? 1 : 0;
  skipSpaces(s, i);
  if (hasColon && !readInt(s, i, b)) { return r; }
  skipSpaces(s, i);
  if (i != s.size() - 1) { return r; }
  if (a < 0 || b < 0 || a < b) { return r; }
  r.present = true;
  r.msb = a;
  r.lsb = b;
  return r;
}

}  // namespace sig
