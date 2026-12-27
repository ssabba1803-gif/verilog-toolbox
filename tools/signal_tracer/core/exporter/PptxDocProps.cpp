#include <sstream>
#include "PptxNamespaces.h"
#include "PptxParts.h"
#include "XmlEscape.h"

namespace sig {
namespace pptx {

// docProps/core.xml — 제목·작성자·시각(고정).
std::string partCore(const std::string& title) {
  std::ostringstream o;
  o << kXmlHead
    << "<cp:coreProperties xmlns:cp=\"http://schemas.openxmlformats.org/"
       "package/2006/metadata/core-properties\" "
       "xmlns:dc=\"http://purl.org/dc/elements/1.1/\" "
       "xmlns:dcterms=\"http://purl.org/dc/terms/\" "
       "xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">"
    << "<dc:title>" << escapeXmlText(title) << "</dc:title>"
    << "<dc:creator>verilog-toolbox Signal Tracer</dc:creator>"
    << "<cp:lastModifiedBy>verilog-toolbox Signal Tracer"
       "</cp:lastModifiedBy>"
    << "<dcterms:created xsi:type=\"dcterms:W3CDTF\">"
       "2026-12-27T00:00:00Z</dcterms:created>"
    << "<dcterms:modified xsi:type=\"dcterms:W3CDTF\">"
       "2026-12-27T00:00:00Z</dcterms:modified>"
    << "</cp:coreProperties>\n";
  return o.str();
}

// docProps/app.xml — 응용 프로그램 이름과 슬라이드 수.
std::string partApp(int n) {
  std::ostringstream o;
  o << kXmlHead
    << "<Properties xmlns=\"http://schemas.openxmlformats.org/"
       "officeDocument/2006/extended-properties\">"
    << "<Application>verilog-toolbox Signal Tracer</Application>"
    << "<PresentationFormat>On-screen Show (4:3)</PresentationFormat>"
    << "<Slides>" << n << "</Slides>"
    << "<Notes>0</Notes><HiddenSlides>0</HiddenSlides>"
    << "<ScaleCrop>false</ScaleCrop><LinksUpToDate>false</LinksUpToDate>"
    << "<SharedDoc>false</SharedDoc><HyperlinksChanged>false"
       "</HyperlinksChanged><AppVersion>16.0000</AppVersion></Properties>\n";
  return o.str();
}

}  // namespace pptx
}  // namespace sig
