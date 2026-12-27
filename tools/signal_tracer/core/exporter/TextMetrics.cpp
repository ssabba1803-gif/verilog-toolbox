#include "TextMetrics.h"

namespace sig {
namespace {

double asciiWeight(char c) {
  if (c == ' ') { return 0.30; }
  if (c == 'i' || c == 'l' || c == '.' || c == ',' || c == ':' ||
      c == ';' || c == '\'' || c == '|' || c == '!' || c == '1' ||
      c == '[' || c == ']' || c == '(' || c == ')') {
    return 0.34;
  }
  if (c == 'W' || c == 'M' || c == 'm' || c == 'w' || c == '@' ||
      c == '%') {
    return 0.86;
  }
  if (c >= 'A' && c <= 'Z') { return 0.66; }
  if (c >= '0' && c <= '9') { return 0.58; }
  return 0.54;
}

double charWeight(unsigned int cp) {
  if (cp < 0x80) { return asciiWeight(static_cast<char>(cp)); }
  if (cp == 0x00B7) { return 0.55; }   // 가운데 점 ·
  if (cp == 0x2026) { return 0.95; }   // 말줄임 …
  if (cp == 0x2014 || cp == 0x2013) { return 1.0; }  // 줄표
  return 1.0;  // 한글·한자·기타 전각 문자
}

}  // namespace

size_t decodeUtf8(const std::string& s, size_t i, unsigned int& cp) {
  unsigned char c = static_cast<unsigned char>(s[i]);
  if (c < 0x80) { cp = c; return 1; }
  if ((c >> 5) == 0x6 && i + 1 < s.size()) {
    cp = ((c & 0x1F) << 6) |
         (static_cast<unsigned char>(s[i + 1]) & 0x3F);
    return 2;
  }
  if ((c >> 4) == 0xE && i + 2 < s.size()) {
    cp = ((c & 0x0F) << 12) |
         ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 6) |
         (static_cast<unsigned char>(s[i + 2]) & 0x3F);
    return 3;
  }
  if ((c >> 3) == 0x1E && i + 3 < s.size()) {
    cp = ((c & 0x07) << 18) |
         ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 12) |
         ((static_cast<unsigned char>(s[i + 2]) & 0x3F) << 6) |
         (static_cast<unsigned char>(s[i + 3]) & 0x3F);
    return 4;
  }
  cp = 0xFFFD;
  return 1;
}

double textWidth(const std::string& s, double sizePt, bool bold) {
  double sum = 0;
  size_t i = 0;
  while (i < s.size()) {
    unsigned int cp = 0;
    i += decodeUtf8(s, i, cp);
    sum += charWeight(cp) * sizePt;
  }
  return sum * (bold ? 1.06 : 1.0);
}

std::string fitText(const std::string& s, double maxW, double sizePt,
                    bool bold) {
  if (textWidth(s, sizePt, bold) <= maxW) { return s; }
  double ell = charWeight(0x2026) * sizePt * (bold ? 1.06 : 1.0);
  double limit = maxW > ell ? maxW - ell : 0;
  std::string out;
  double used = 0;
  size_t i = 0;
  while (i < s.size()) {
    unsigned int cp = 0;
    size_t n = decodeUtf8(s, i, cp);
    double w = charWeight(cp) * sizePt * (bold ? 1.06 : 1.0);
    if (used + w > limit) { break; }
    out.append(s, i, n);
    used += w;
    i += n;
  }
  return out + "…";
}

}  // namespace sig
