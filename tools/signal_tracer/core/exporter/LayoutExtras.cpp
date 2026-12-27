#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

// 잘린 항목 "+N건 더" 안내와 빈 열 안내 상자를 패널에 그린다.
void drawDiagramExtras(LayoutPlan& plan, const TraceResult& r,
                       const StackGeom& gl, const StackGeom& gr,
                       int lShown, int rShown, bool hasL, bool hasR) {
  int lMore = static_cast<int>(r.drivers.size() + r.topIns.size()) - lShown;
  int rMore = static_cast<int>(r.loads.size() + r.topOuts.size()) - rShown;
  if (lMore > 0) {
    Box mb{lay::kLeftX, gl.startY + lShown * (gl.boxH + gl.gap),
           lay::kLeftW, gl.boxH};
    drawMoreSlot(plan, mb, lMore);
  }
  if (rMore > 0) {
    Box mb{lay::kRightX, gr.startY + rShown * (gr.boxH + gr.gap),
           lay::kRightW, gr.boxH};
    drawMoreSlot(plan, mb, rMore);
  }
  if (!hasL) {
    Box g{lay::kLeftX, lay::kContentTop + 38, lay::kLeftW, 112};
    drawGhostBox(plan, g, "Driver 없음",
                 r.found ? "구동원 미검출" : "신호 없음", r.found);
  }
  if (!hasR) {
    Box g{lay::kRightX, lay::kContentTop + 50, lay::kRightW, 64};
    drawGhostBox(plan, g, "연결된 Load 없음",
                 r.found ? "소비처 0건" : "추적 결과 없음", false);
  }
}

}  // namespace sig
