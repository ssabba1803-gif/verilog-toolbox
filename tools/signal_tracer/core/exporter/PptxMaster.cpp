#include <sstream>
#include "PptxNamespaces.h"
#include "PptxParts.h"

namespace sig {
namespace pptx {

namespace {

// 빈 그룹 도형 트리 (마스터·레이아웃 공용).
std::string emptyTree() {
  return "<p:spTree><p:nvGrpSpPr><p:cNvPr id=\"1\" name=\"\"/>"
         "<p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr><p:grpSpPr><a:xfrm>"
         "<a:off x=\"0\" y=\"0\"/><a:ext cx=\"0\" cy=\"0\"/>"
         "<a:chOff x=\"0\" y=\"0\"/><a:chExt cx=\"0\" cy=\"0\"/>"
         "</a:xfrm></p:grpSpPr></p:spTree>";
}

std::string sldHead(const char* extra) {
  return std::string(kXmlHead) + "<p:sldMaster xmlns:a=\"" + kNsA +
         "\" xmlns:r=\"" + kNsR + "\" xmlns:p=\"" + kNsP + "\"" + extra +
         ">";
}

}  // namespace

// ppt/slideMasters/slideMaster1.xml — 빈 마스터 + 레이아웃 목록.
std::string partSlideMaster() {
  std::ostringstream o;
  o << sldHead("")
    << "<p:cSld><p:bg><p:bgRef idx=\"1001\">"
       "<a:schemeClr val=\"bg1\"/></p:bgRef></p:bg>"
    << emptyTree() << "</p:cSld>"
    << "<p:clrMap bg1=\"lt1\" tx1=\"dk1\" bg2=\"lt2\" tx2=\"dk2\" "
       "accent1=\"accent1\" accent2=\"accent2\" accent3=\"accent3\" "
       "accent4=\"accent4\" accent5=\"accent5\" accent6=\"accent6\" "
       "hlink=\"hlink\" folHlink=\"folHlink\"/>"
    << "<p:sldLayoutIdLst><p:sldLayoutId id=\"2147483649\" r:id=\"rId1\"/>"
       "</p:sldLayoutIdLst>"
    << "<p:txStyles><p:titleStyle/><p:bodyStyle/><p:otherStyle/>"
       "</p:txStyles></p:sldMaster>\n";
  return o.str();
}

// ppt/slideMasters/_rels/slideMaster1.xml.rels — 레이아웃 + 테마.
std::string partSlideMasterRels() {
  std::ostringstream o;
  o << kXmlHead << "<Relationships xmlns=\"" << kNsRel << "\">"
    << "<Relationship Id=\"rId1\" Type=\"" << kRelBase
    << "slideLayout\" Target=\"../slideLayouts/slideLayout1.xml\"/>"
    << "<Relationship Id=\"rId2\" Type=\"" << kRelBase
    << "theme\" Target=\"../theme/theme1.xml\"/>"
    << "</Relationships>\n";
  return o.str();
}

// ppt/slideLayouts/slideLayout1.xml — 빈(blank) 레이아웃.
std::string partSlideLayout() {
  std::ostringstream o;
  o << kXmlHead << "<p:sldLayout xmlns:a=\"" << kNsA << "\" xmlns:r=\""
    << kNsR << "\" xmlns:p=\"" << kNsP
    << "\" type=\"blank\" preserve=\"1\">"
    << "<p:cSld name=\"Blank\">" << emptyTree() << "</p:cSld>"
    << "<p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr></p:sldLayout>\n";
  return o.str();
}

// ppt/slideLayouts/_rels/slideLayout1.xml.rels — 마스터로 되돌아가는 관계.
std::string partSlideLayoutRels() {
  std::ostringstream o;
  o << kXmlHead << "<Relationships xmlns=\"" << kNsRel << "\">"
    << "<Relationship Id=\"rId1\" Type=\"" << kRelBase
    << "slideMaster\" Target=\"../slideMasters/slideMaster1.xml\"/>"
    << "</Relationships>\n";
  return o.str();
}

// ppt/slides/_rels/slideN.xml.rels — 슬라이드가 blank 레이아웃을 참조.
std::string partSlideRels() {
  std::ostringstream o;
  o << kXmlHead << "<Relationships xmlns=\"" << kNsRel << "\"><Relationship"
    << " Id=\"rId1\" Type=\"" << kRelBase
    << "slideLayout\" Target=\"../slideLayouts/slideLayout1.xml\"/>"
    << "</Relationships>\n";
  return o.str();
}

}  // namespace pptx
}  // namespace sig
