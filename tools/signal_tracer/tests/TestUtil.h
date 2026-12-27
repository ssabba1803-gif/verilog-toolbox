#pragma once
#include "../core/tracer/TraceTypes.h"
#include "../core/exporter/LayoutBuilder.h"

namespace testutil {

// 추적 결과 하나로 슬라이드 스펙을 만든다.
inline sig::SlideSpec specOf(const sig::TraceResult& r, int page = 1,
                             int total = 1) {
  sig::SlideSpec s;
  s.result = r;
  s.page = page;
  s.total = total;
  return s;
}

}  // namespace testutil
