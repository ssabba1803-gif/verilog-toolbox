#include "LayoutBuilder.h"
#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

// 흰 배경 위에 헤더 -> 블록도 -> 요약표 -> 푸터 순서로 그린다.
LayoutPlan buildLayout(const SlideSpec& spec) {
  LayoutPlan plan;
  plan.addRect(0, 0, lay::kW, lay::kH, 0, theme::kWhite, "", 0);
  buildHeader(plan, spec);
  buildDiagram(plan, spec);
  buildTable(plan, spec);
  buildFooter(plan, spec);
  return plan;
}

}  // namespace sig
