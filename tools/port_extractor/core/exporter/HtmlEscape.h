#pragma once
#include <string>

namespace vpe {

// 인라인 HTML 표 셀용 텍스트 이스케이프(제어문자·줄바꿈·탭은 공백으로).
inline std::string escapeHtmlText(const std::string& s) {
  std::string out;
  for (char c : s) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (c == '&') { out += "&amp;"; continue; }
    if (c == '<') { out += "&lt;"; continue; }
    if (c == '>') { out += "&gt;"; continue; }
    if (c == '"') { out += "&quot;"; continue; }
    if (c == '\'') { out += "&#39;"; continue; }
    if (u < 0x20 || u == 0x7F) { out += " "; continue; }
    out.push_back(c);
  }
  return out;
}

}  // namespace vpe
