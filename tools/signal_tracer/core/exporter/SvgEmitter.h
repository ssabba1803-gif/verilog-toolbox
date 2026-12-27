#pragma once
#include <string>
#include "LayoutBuilder.h"
#include "LayoutPlan.h"

namespace sig {

// 기본 요소(rect/line/path/text)만 쓰는 LG 스타일 4:3 SVG 문자열.
std::string emitSvgPlan(const LayoutPlan& plan);
std::string emitSvg(const SlideSpec& spec);
bool writeSvgFile(const std::string& path, const SlideSpec& spec,
                  std::string* err);

}  // namespace sig
