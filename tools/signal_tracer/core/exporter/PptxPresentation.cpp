#include <sstream>
#include "PptxNamespaces.h"
#include "PptxParts.h"

namespace sig {
namespace pptx {

// ppt/presentation.xml — 4:3 슬라이드 크기와 슬라이드 목록.
std::string partPresentation(int n) {
  std::ostringstream o;
  o << kXmlHead << "<p:presentation xmlns:a=\"" << kNsA << "\" xmlns:r=\""
    << kNsR << "\" xmlns:p=\"" << kNsP << "\">"
    << "<p:sldMasterIdLst><p:sldMasterId id=\"2147483648\" "
       "r:id=\"rId1\"/></p:sldMasterIdLst><p:sldIdLst>";
  for (int i = 0; i < n; ++i) {
    o << "<p:sldId id=\"" << (256 + i) << "\" r:id=\"rId" << (2 + i)
      << "\"/>";
  }
  o << "</p:sldIdLst><p:sldSz cx=\"9144000\" cy=\"6858000\"/>"
    << "<p:notesSz cx=\"6858000\" cy=\"9144000\"/></p:presentation>\n";
  return o.str();
}

// ppt/_rels/presentation.xml.rels — 마스터, 슬라이드들, presProps.
std::string partPresentationRels(int n) {
  std::ostringstream o;
  o << kXmlHead << "<Relationships xmlns=\"" << kNsRel << "\">"
    << "<Relationship Id=\"rId1\" Type=\"" << kRelBase
    << "slideMaster\" Target=\"slideMasters/slideMaster1.xml\"/>";
  for (int i = 0; i < n; ++i) {
    o << "<Relationship Id=\"rId" << (2 + i) << "\" Type=\"" << kRelBase
      << "slide\" Target=\"slides/slide" << (1 + i) << ".xml\"/>";
  }
  o << "<Relationship Id=\"rId" << (2 + n) << "\" Type=\"" << kRelBase
    << "presProps\" Target=\"presProps.xml\"/></Relationships>\n";
  return o.str();
}

// ppt/presProps.xml — 빈 프레젠테이션 속성.
std::string partPresProps() {
  return std::string(kXmlHead) + "<p:presentationPr xmlns:a=\"" + kNsA +
         "\" xmlns:r=\"" + kNsR + "\" xmlns:p=\"" + kNsP + "\"/>\n";
}

}  // namespace pptx
}  // namespace sig
