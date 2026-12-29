#include <cctype>
#include <optional>
#include <string>
#include "JsonParserClass.h"

namespace vpe {
namespace {
void appendUtf8(std::string& out, unsigned cp) {
  if (cp < 0x80) { out.push_back(static_cast<char>(cp)); return; }
  if (cp < 0x800) {
    out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    return;
  }
  out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
  out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
  out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
}
size_t skipDigits(const std::string& t, size_t p) {
  while (p < t.size() &&
         std::isdigit(static_cast<unsigned char>(t[p]))) {
    ++p;
  }
  return p;
}
bool consumeFrac(const std::string& t, size_t& p) {
  if (p >= t.size() || t[p] != '.') { return true; }
  const size_t end = skipDigits(t, p + 1);
  if (end == p + 1) { return false; }
  p = end;
  return true;
}
bool consumeExp(const std::string& t, size_t& p) {
  if (p >= t.size() || (t[p] != 'e' && t[p] != 'E')) { return true; }
  size_t q = p + 1;
  if (q < t.size() && (t[q] == '+' || t[q] == '-')) { ++q; }
  const size_t end = skipDigits(t, q);
  if (end == q) { return false; }
  p = end;
  return true;
}
}  // namespace

std::optional<std::string> JsonParser::parseString() {
  if (pos_ >= t_.size() || t_[pos_] != '"') { return std::nullopt; }
  ++pos_;
  std::string out;
  while (pos_ < t_.size()) {
    char c = t_[pos_++];
    if (c == '"') { return out; }
    if (c != '\\') { out.push_back(c); continue; }
    if (!parseEscape(out)) { return std::nullopt; }
  }
  return std::nullopt;
}

bool JsonParser::parseEscape(std::string& out) {
  if (pos_ >= t_.size()) { return false; }
  char e = t_[pos_++];
  if (e == '"' || e == '\\' || e == '/') { out.push_back(e); return true; }
  if (e == 'b') { out.push_back('\b'); return true; }
  if (e == 'f') { out.push_back('\f'); return true; }
  if (e == 'n') { out.push_back('\n'); return true; }
  if (e == 'r') { out.push_back('\r'); return true; }
  if (e == 't') { out.push_back('\t'); return true; }
  if (e == 'u') { return parseHex4(out); }
  return false;
}

bool JsonParser::parseHex4(std::string& out) {
  if (pos_ + 4 > t_.size()) { return false; }
  unsigned cp = 0;
  for (size_t i = 0; i < 4; ++i) {
    char c = t_[pos_ + i];
    cp <<= 4;
    unsigned d = 0;
    if (c >= '0' && c <= '9') { d = static_cast<unsigned>(c - '0'); }
    else if (c >= 'a' && c <= 'f') { d = static_cast<unsigned>(c - 'a' + 10); }
    else if (c >= 'A' && c <= 'F') { d = static_cast<unsigned>(c - 'A' + 10); }
    else { return false; }
    cp |= d;
  }
  pos_ += 4;
  appendUtf8(out, cp);
  return true;
}

std::optional<double> JsonParser::parseNumber() {
  const size_t start = pos_;
  size_t p = pos_;
  if (p < t_.size() && t_[p] == '-') { ++p; }
  const size_t intStart = p;
  p = skipDigits(t_, p);
  if (p == intStart) { return std::nullopt; }
  if (p - intStart > 1 && t_[intStart] == '0') { return std::nullopt; }
  if (!consumeFrac(t_, p)) { return std::nullopt; }
  if (!consumeExp(t_, p)) { return std::nullopt; }
  pos_ = p;
  try {
    return std::stod(t_.substr(start, pos_ - start));
  } catch (...) {
    return std::nullopt;
  }
}
}  // namespace vpe
