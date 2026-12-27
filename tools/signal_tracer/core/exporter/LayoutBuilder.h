#pragma once
#include <string>
#include "../tracer/TraceTypes.h"
#include "LayoutPlan.h"

namespace sig {

// 슬라이드 한 장에 들어갈 신호 하나와 페이지 정보.
struct SlideSpec {
  TraceResult result;
  int page = 1;
  int total = 1;
  std::string caption;  // 비어 있으면 "SIGNAL TRACE | <signal>" 자동
};

// 추적 결과를 4:3 슬라이드 그리기 명령으로 바꾼다.
LayoutPlan buildLayout(const SlideSpec& spec);

}  // namespace sig
