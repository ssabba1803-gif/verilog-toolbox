#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include "PptxShapes.h"

namespace sig {
namespace pptx {

long emu(double pt) { return std::lround(pt * 12700.0); }

std::string hexVal(const std::string& c) {
  if (!c.empty() && c[0] == '#') { return c.substr(1); }
  return c;
}

// 선 스타일: 색·굵기·점선·끝 화살표를 DrawingML a:ln 으로 만든다.
std::string lnXml(const std::string& color, double wPt, bool dash,
                  bool arrow) {
  if (color.empty()) { return "<a:ln><a:noFill/></a:ln>"; }
  std::ostringstream o;
  o << "<a:ln w=\"" << std::lround(wPt * 12700.0)
    << "\"><a:solidFill><a:srgbClr val=\"" << hexVal(color)
    << "\"/></a:solidFill>";
  if (dash) { o << "<a:prstDash val=\"dash\"/>"; }
  if (arrow) { o << "<a:tailEnd type=\"triangle\" w=\"med\" len=\"med\"/>"; }
  o << "</a:ln>";
  return o.str();
}

// 사각형/둥근 사각형 도형 (p:sp). PowerPoint에서 개별 도형으로 편집된다.
std::string spRectXml(int id, const LRect& r) {
  long minSide = emu(r.w < r.h ? r.w : r.h);
  long adj = minSide > 0 ? std::lround(r.rx / minSide * 100000.0) : 0;
  if (adj > 50000) { adj = 50000; }
  std::string geom = r.rx > 0 ? "roundRect" : "rect";
  std::string av = "<a:avLst/>";
  if (r.rx > 0) {
    av = "<a:avLst><a:gd name=\"adj\" fmla=\"val " + std::to_string(adj) +
         "\"/></a:avLst>";
  }
  std::string fill = "<a:noFill/>";
  if (!r.fill.empty()) {
    fill = "<a:solidFill><a:srgbClr val=\"" + hexVal(r.fill) +
           "\"/></a:solidFill>";
  }
  std::ostringstream o;
  o << "<p:sp><p:nvSpPr><p:cNvPr id=\"" << id << "\" name=\"Rect " << id
    << "\"/><p:cNvSpPr/><p:nvPr/></p:nvSpPr><p:spPr><a:xfrm><a:off x=\""
    << emu(r.x) << "\" y=\"" << emu(r.y) << "\"/><a:ext cx=\"" << emu(r.w)
    << "\" cy=\"" << emu(r.h) << "\"/></a:xfrm><a:prstGeom prst=\"" << geom
    << "\">" << av << "</a:prstGeom>" << fill
    << lnXml(r.stroke, r.strokeW, r.dash, false)
    << "<a:effectLst/></p:spPr><p:txBody><a:bodyPr/><a:lstStyle/><a:p/>"
       "</p:txBody></p:sp>";
  return o.str();
}

// 직결선/화살표 커넥터 (p:cxnSp) — 양 끝점의 좌표를 그대로 옮긴다.
std::string spLineXml(int id, const LLine& l) {
  long x1 = emu(l.x1);
  long y1 = emu(l.y1);
  long x2 = emu(l.x2);
  long y2 = emu(l.y2);
  long ox = std::min(x1, x2);
  long oy = std::min(y1, y2);
  long cx = std::labs(x2 - x1);
  long cy = std::labs(y2 - y1);
  std::string flip =
      std::string(x2 < x1 ? " flipH=\"1\"" : "") +
      (y2 < y1 ? " flipV=\"1\"" : "");
  std::ostringstream o;
  o << "<p:cxnSp><p:nvCxnSpPr><p:cNvPr id=\"" << id << "\" name=\"Line "
    << id << "\"/><p:cNvCxnSpPr/><p:nvPr/></p:nvCxnSpPr><p:spPr><a:xfrm"
    << flip << "><a:off x=\"" << ox << "\" y=\"" << oy << "\"/><a:ext cx=\""
    << cx << "\" cy=\"" << cy << "\"/></a:xfrm><a:prstGeom prst=\"line\">"
    << "<a:avLst/></a:prstGeom>"
    << lnXml(l.stroke, l.width, l.dash, l.arrowEnd)
    << "</p:spPr></p:cxnSp>";
  return o.str();
}

}  // namespace pptx
}  // namespace sig
