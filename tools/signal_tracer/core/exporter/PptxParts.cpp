#include <sstream>
#include "PptxNamespaces.h"
#include "PptxParts.h"

namespace sig {
namespace pptx {

// [Content_Types].xml — 모든 파트의 MIME 형식을 등록한다.
std::string partContentTypes(int n) {
  std::ostringstream o;
  o << kXmlHead
    << "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/"
       "content-types\">"
    << "<Default Extension=\"rels\" ContentType=\"application/"
       "vnd.openxmlformats-package.relationships+xml\"/>"
    << "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
    << "<Override PartName=\"/ppt/presentation.xml\" ContentType=\""
       "application/vnd.openxmlformats-officedocument.presentationml."
       "presentation.main+xml\"/>";
  for (int i = 1; i <= n; ++i) {
    o << "<Override PartName=\"/ppt/slides/slide" << i
      << ".xml\" ContentType=\"application/vnd.openxmlformats-officedocu"
         "ment.presentationml.slide+xml\"/>";
  }
  o << "<Override PartName=\"/ppt/slideMasters/slideMaster1.xml\" "
       "ContentType=\"application/vnd.openxmlformats-officedocument."
       "presentationml.slideMaster+xml\"/>"
    << "<Override PartName=\"/ppt/slideLayouts/slideLayout1.xml\" "
       "ContentType=\"application/vnd.openxmlformats-officedocument."
       "presentationml.slideLayout+xml\"/>"
    << "<Override PartName=\"/ppt/theme/theme1.xml\" ContentType=\""
       "application/vnd.openxmlformats-officedocument.theme+xml\"/>"
    << "<Override PartName=\"/ppt/presProps.xml\" ContentType=\""
       "application/vnd.openxmlformats-officedocument.presentationml."
       "presProps+xml\"/>"
    << "<Override PartName=\"/docProps/core.xml\" ContentType=\""
       "application/vnd.openxmlformats-package.core-properties+xml\"/>"
    << "<Override PartName=\"/docProps/app.xml\" ContentType=\""
       "application/vnd.openxmlformats-officedocument.extended-"
       "properties+xml\"/></Types>\n";
  return o.str();
}

// _rels/.rels — 패키지 루트 관계(본문, 속성).
std::string partRelsRoot() {
  std::ostringstream o;
  o << kXmlHead << "<Relationships xmlns=\"" << kNsRel << "\">"
    << "<Relationship Id=\"rId1\" Type=\"" << kRelBase
    << "officeDocument\" Target=\"ppt/presentation.xml\"/>"
    << "<Relationship Id=\"rId2\" Type=\"http://schemas.openxmlformats."
       "org/package/2006/relationships/metadata/core-properties\" "
       "Target=\"docProps/core.xml\"/>"
    << "<Relationship Id=\"rId3\" Type=\"" << kRelBase
    << "extended-properties\" Target=\"docProps/app.xml\"/>"
    << "</Relationships>\n";
  return o.str();
}

}  // namespace pptx
}  // namespace sig
