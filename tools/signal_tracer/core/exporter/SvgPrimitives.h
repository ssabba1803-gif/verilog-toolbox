#pragma once
#include <ostream>
#include <string>
#include "LayoutPlan.h"

namespace sig {
namespace svgdetail {

std::string num(double v);  // 소수점 둘째 자리까지, 뒤의 0은 제거
void emitStroke(std::ostream& o, const LRect& r);
void emitRect(std::ostream& o, const LRect& r);
void emitLine(std::ostream& o, const LLine& l);
void emitText(std::ostream& o, const LText& t);

}  // namespace svgdetail
}  // namespace sig
