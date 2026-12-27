#include "SvgPrimitives.h"
#include <cmath>
#include <cstdio>
#include "TextMetrics.h"
#include "Theme.h"
#include "XmlEscape.h"

namespace sig {
namespace svgdetail {

std::string num(double v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%.2f", v);
  std::string s(buf);
  while (!s.empty() && s.back() == '0') { s.pop_back(); }
  if (!s.empty() && s.back() == '.') { s.pop_back(); }
  return s;
}

// rect: fill/stroke/rx/점선을 그대로 옮긴다.
void emitRect(std::ostream& o, const LRect& r) {
  o << "<rect x=\"" << num(r.x) << "\" y=\"" << num(r.y) << "\" width=\""
    << num(r.w) << "\" height=\"" << num(r.h) << "\"";
  if (r.rx > 0) { o << " rx=\"" << num(r.rx) << "\""; }
  o << " fill=\"" << (r.fill.empty() ? "none" : r.fill) << "\"";
  if (!r.stroke.empty()) { emitStroke(o, r); }
  o << "/>\n";
}

void emitStroke(std::ostream& o, const LRect& r) {
  o << " stroke=\"" << r.stroke << "\" stroke-width=\""
    << num(r.strokeW) << "\"";
  if (!r.dash) { return; }
  o << " stroke-dasharray=\"" << num(r.strokeW * 3.2) << " "
    << num(r.strokeW * 2.2) << "\"";
}

// 화살촉 path (기본 요소 path만 사용).
void emitArrow(std::ostream& o, const LLine& l, double ux, double uy) {
  double hx = l.x2 - ux * 7.0;
  double hy = l.y2 - uy * 7.0;
  double px = -uy * 3.2;
  double py = ux * 3.2;
  o << "<path d=\"M " << num(l.x2) << " " << num(l.y2) << " L "
    << num(hx + px) << " " << num(hy + py) << " L " << num(hx - px) << " "
    << num(hy - py) << " Z\" fill=\"" << l.stroke << "\"/>\n";
}

void emitLine(std::ostream& o, const LLine& l) {
  double len = std::hypot(l.x2 - l.x1, l.y2 - l.y1);
  double ux = len > 0.001 ? (l.x2 - l.x1) / len : 1.0;
  double uy = len > 0.001 ? (l.y2 - l.y1) / len : 0.0;
  double ex = l.arrowEnd ? l.x2 - ux * 6.0 : l.x2;
  double ey = l.arrowEnd ? l.y2 - uy * 6.0 : l.y2;
  o << "<line x1=\"" << num(l.x1) << "\" y1=\"" << num(l.y1) << "\" x2=\""
    << num(ex) << "\" y2=\"" << num(ey) << "\" stroke=\"" << l.stroke
    << "\" stroke-width=\"" << num(l.width) << "\"";
  if (l.dash) {
    o << " stroke-dasharray=\"" << num(l.width * 2.6) << " "
      << num(l.width * 2.0) << "\"";
  }
  o << "/>\n";
  if (l.arrowEnd) { emitArrow(o, l, ux, uy); }
}

// 텍스트: 상자 기준 정렬(좌/중앙/우)에 맞춰 기준선(baseline)을 계산한다.
void emitText(std::ostream& o, const LText& t) {
  std::string s = fitText(t.text, t.w - 1, t.size, t.bold);
  double x = t.x;
  const char* anchor = "start";
  if (t.align == LAlign::Center) {
    x = t.x + t.w / 2;
    anchor = "middle";
  }
  if (t.align == LAlign::Right) {
    x = t.x + t.w;
    anchor = "end";
  }
  double baseline = t.y + t.h / 2 + t.size * 0.35;
  o << "<text x=\"" << num(x) << "\" y=\"" << num(baseline) << "\""
    << " font-family=\"" << theme::kFontStack << "\" font-size=\""
    << num(t.size) << "\"";
  if (t.bold) { o << " font-weight=\"700\""; }
  o << " fill=\"" << t.color << "\"";
  if (t.align != LAlign::Left) { o << " text-anchor=\"" << anchor << "\""; }
  o << ">" << escapeXmlText(s) << "</text>\n";
}

}  // namespace svgdetail
}  // namespace sig
