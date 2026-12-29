#include "PptxNamespaces.h"
#include "PptxParts.h"

namespace sig {
namespace pptx {

// ppt/theme/theme1.xml — 최소 표준 테마 (색·글꼴·서식 목록 3종 이상).
std::string partTheme() {
  std::string s = kXmlHead;
  s += "<a:theme xmlns:a=\"";
  s += kNsA;
  s += "\" name=\"Signal Tracer\"><a:themeElements>";
  s += "<a:clrScheme name=\"Pickle Signal\">";
  s += "<a:dk1><a:sysClr val=\"windowText\" lastClr=\"000000\"/></a:dk1>";
  s += "<a:lt1><a:sysClr val=\"window\" lastClr=\"FFFFFF\"/></a:lt1>";
  s += "<a:dk2><a:srgbClr val=\"1F2937\"/></a:dk2>";
  s += "<a:lt2><a:srgbClr val=\"F5F3FF\"/></a:lt2>";
  s += "<a:accent1><a:srgbClr val=\"8B5CF6\"/></a:accent1>";
  s += "<a:accent2><a:srgbClr val=\"5B21B6\"/></a:accent2>";
  s += "<a:accent3><a:srgbClr val=\"1F7A4C\"/></a:accent3>";
  s += "<a:accent4><a:srgbClr val=\"B45309\"/></a:accent4>";
  s += "<a:accent5><a:srgbClr val=\"667085\"/></a:accent5>";
  s += "<a:accent6><a:srgbClr val=\"D9DDE3\"/></a:accent6>";
  s += "<a:hlink><a:srgbClr val=\"5B21B6\"/></a:hlink>";
  s += "<a:folHlink><a:srgbClr val=\"6B21A8\"/></a:folHlink>";
  s += "</a:clrScheme>";
  s += "<a:fontScheme name=\"Pickle Signal\">";
  s += "<a:majorFont><a:latin typeface=\"Malgun Gothic\"/>";
  s += "<a:ea typeface=\"Malgun Gothic\"/><a:cs typeface=\"\"/>"
       "</a:majorFont>";
  s += "<a:minorFont><a:latin typeface=\"Malgun Gothic\"/>";
  s += "<a:ea typeface=\"Malgun Gothic\"/><a:cs typeface=\"\"/>"
       "</a:minorFont></a:fontScheme>";
  s += "<a:fmtScheme name=\"Pickle Signal\">";
  s += "<a:fillStyleLst>";
  for (int i = 0; i < 3; ++i) {
    s += "<a:solidFill><a:schemeClr val=\"phClr\"/></a:solidFill>";
  }
  s += "</a:fillStyleLst><a:lnStyleLst>";
  const char* widths[3] = {"9525", "19050", "28575"};
  for (int i = 0; i < 3; ++i) {
    s += "<a:ln w=\"";
    s += widths[i];
    s += "\"><a:solidFill><a:schemeClr val=\"phClr\"/></a:solidFill></a:ln>";
  }
  s += "</a:lnStyleLst><a:effectStyleLst>";
  for (int i = 0; i < 3; ++i) {
    s += "<a:effectStyle><a:effectLst/></a:effectStyle>";
  }
  s += "</a:effectStyleLst><a:bgFillStyleLst>";
  for (int i = 0; i < 3; ++i) {
    s += "<a:solidFill><a:schemeClr val=\"phClr\"/></a:solidFill>";
  }
  s += "</a:bgFillStyleLst></a:fmtScheme></a:themeElements>";
  s += "<a:objectDefaults/><a:extraClrSchemeLst/></a:theme>\n";
  return s;
}

}  // namespace pptx
}  // namespace sig
