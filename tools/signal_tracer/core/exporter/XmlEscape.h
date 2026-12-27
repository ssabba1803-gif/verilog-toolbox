#pragma once
#include <string>

namespace sig {

// SVG·PPTX 텍스트/속성용 XML 이스케이프. 제어문자는 공백으로 바꾼다.
inline std::string escapeXmlText(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 16);
  for (char c : s) {
    unsigned char u = static_cast<unsigned char>(c);
    if (c == '&') { out += "&amp;"; continue; }
    if (c == '<') { out += "&lt;"; continue; }
    if (c == '>') { out += "&gt;"; continue; }
    if (c == '"') { out += "&quot;"; continue; }
    if (c == '\'') { out += "&#39;"; continue; }
    if (u < 0x20 || u == 0x7F) { out += ' '; continue; }
    out.push_back(c);
  }
  return out;
}

}  // namespace sig
