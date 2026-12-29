#pragma once
#include <string>
#include "LayoutPlan.h"

namespace sig {
namespace pptx {

long emu(double pt);                   // pt -> EMU (1pt = 12700)
std::string hexVal(const std::string& c);  // "#8B5CF6" -> "8B5CF6"
std::string lnXml(const std::string& color, double wPt, bool dash,
                  bool arrow);         // a:ln 요소
std::string spRectXml(int id, const LRect& r);
std::string spLineXml(int id, const LLine& l);
std::string spTextXml(int id, const LText& t);
std::string partSlideXml(const LayoutPlan& plan);

}  // namespace pptx
}  // namespace sig
