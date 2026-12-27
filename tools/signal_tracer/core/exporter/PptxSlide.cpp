#include <cmath>
#include <sstream>
#include "PptxNamespaces.h"
#include "PptxShapes.h"
#include "TextMetrics.h"
#include "Theme.h"
#include "XmlEscape.h"

namespace sig {
namespace pptx {
namespace {

std::string alignName(LAlign a) {
  if (a == LAlign::Center) { return "ctr"; }
  if (a == LAlign::Right) { return "r"; }
  return "l";
}

}  // namespace

// 텍스트 상자 도형 (편집 가능한 txBox). 빈 문자열이면 생략한다.
std::string spTextXml(int id, const LText& t) {
  std::string s = fitText(t.text, t.w - 1, t.size, t.bold);
  if (s.empty()) { return std::string(); }
  std::ostringstream o;
  o << "<p:sp><p:nvSpPr><p:cNvPr id=\"" << id << "\" name=\"Text " << id
    << "\"/><p:cNvSpPr txBox=\"1\"/><p:nvPr/></p:nvSpPr><p:spPr><a:xfrm>"
    << "<a:off x=\"" << emu(t.x) << "\" y=\"" << emu(t.y)
    << "\"/><a:ext cx=\"" << emu(t.w) << "\" cy=\"" << emu(t.h)
    << "\"/></a:xfrm><a:prstGeom prst=\"rect\"><a:avLst/></a:prstGeom>"
    << "<a:noFill/><a:ln><a:noFill/></a:ln></p:spPr><p:txBody>"
    << "<a:bodyPr wrap=\"none\" lIns=\"0\" tIns=\"0\" rIns=\"0\" bIns=\"0\" "
       "anchor=\"ctr\"><a:noAutofit/></a:bodyPr><a:lstStyle/><a:p>"
    << "<a:pPr algn=\"" << alignName(t.align) << "\"/>"
    << "<a:r><a:rPr lang=\"ko-KR\" sz=\"" << std::lround(t.size * 100.0)
    << "\"";
  if (t.bold) { o << " b=\"1\""; }
  o << " dirty=\"0\"><a:solidFill><a:srgbClr val=\"" << hexVal(t.color)
    << "\"/></a:solidFill><a:latin typeface=\"" << theme::kPptFont
    << "\"/><a:ea typeface=\"" << theme::kPptFont
    << "\"/><a:cs typeface=\"" << theme::kPptFont
    << "\"/></a:rPr><a:t xml:space=\"preserve\">" << escapeXmlText(s)
    << "</a:t></a:r></a:p></p:txBody></p:sp>";
  return o.str();
}

// 슬라이드 XML 한 장: 흰 배경 + 도형 트리(모든 요소가 개별 도형).
std::string partSlideXml(const LayoutPlan& plan) {
  std::ostringstream o;
  o << kXmlHead << "<p:sld xmlns:a=\"" << kNsA << "\" xmlns:r=\"" << kNsR
    << "\" xmlns:p=\"" << kNsP << "\"><p:cSld><p:bg><p:bgPr><a:solidFill>"
    << "<a:srgbClr val=\"FFFFFF\"/></a:solidFill><a:effectLst/></p:bgPr>"
    << "</p:bg><p:spTree><p:nvGrpSpPr><p:cNvPr id=\"1\" name=\"\"/>"
    << "<p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr><p:grpSpPr><a:xfrm>"
    << "<a:off x=\"0\" y=\"0\"/><a:ext cx=\"0\" cy=\"0\"/>"
    << "<a:chOff x=\"0\" y=\"0\"/><a:chExt cx=\"0\" cy=\"0\"/></a:xfrm>"
    << "</p:grpSpPr>";
  int id = 2;
  for (const LItem& it : plan.items) {
    if (it.kind == LKind::Rect) { o << spRectXml(id, it.rect); }
    if (it.kind == LKind::Line) { o << spLineXml(id, it.line); }
    if (it.kind == LKind::Text) { o << spTextXml(id, it.text); }
    ++id;
  }
  o << "</p:spTree></p:cSld><p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr>"
    << "</p:sld>\n";
  return o.str();
}

}  // namespace pptx
}  // namespace sig
