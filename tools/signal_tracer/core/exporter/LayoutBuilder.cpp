#include "LayoutBuilder.h"
#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

// 흰 배경 위에 Top Hierarchy View 블록도 -> 연결 상세 요약표만 그린다.
LayoutPlan buildLayout(const SlideSpec& spec) {
  LayoutPlan plan;
  plan.addRect(0, 0, lay::kW, lay::kH, 0, theme::kWhite, "", 0);
  buildDiagram(plan, spec);
  buildTable(plan, spec);
  return plan;
}

}  // namespace sig
