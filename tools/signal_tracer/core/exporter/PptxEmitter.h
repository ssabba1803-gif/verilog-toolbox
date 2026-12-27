#pragma once
#include <string>
#include <vector>
#include "LayoutBuilder.h"
#include "PptxParts.h"

namespace sig {

// 네이티브 편집 가능한 4:3 .pptx 저장 (외부 라이브러리 없음).
// 슬라이드마다 SlideSpec 하나가 들어가고 page/total로 쪽 번호를 매긴다.
bool writePptx(const std::string& path, const std::vector<SlideSpec>& slides,
               const PptxOptions& opt, std::string* err);

}  // namespace sig
