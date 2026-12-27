#include <algorithm>
#include "LayoutInternal.h"
#include "TextMetrics.h"
#include "Theme.h"

namespace sig {

// 정션 세로선, 분기 화살표, 분기 라벨, 트렁크 신호 알약을 그린다.
void drawConnectors(LayoutPlan& plan, const TraceResult& r,
                    const std::vector<Box>& rbox,
                    const std::vector<const TraceNode*>& right,
                    const Box& firstLeft, double topY, double botY,
                    const std::string& trunk) {
  plan.addLine(lay::kJunctionX, topY, lay::kJunctionX, botY, trunk, 2.0);
  double fy = firstLeft.y + firstLeft.h / 2;
  plan.addRect(lay::kJunctionX - 3.4, fy - 3.4, 6.8, 6.8, 3.4, trunk, "", 0);
  for (size_t i = 0; i < rbox.size(); ++i) {
    const Box& b = rbox[i];
    const TraceNode& n = *right[i];
    std::string color = branchColor(n, trunk);
    bool dash = n.role == TraceRole::TopOut;
    double cy = b.y + b.h / 2;
    plan.addLine(lay::kJunctionX, cy, b.x, cy, color, 2.0, dash, true);
    plan.addText(314, cy - 15, 154, 12, branchLabel(n, r), 8.5, false,
                 color, LAlign::Center);
  }
  std::string tt = r.signal + r.sliceText;
  double maxW = lay::kJunctionX - 8 - lay::kTrunkX;
  double pw = std::min(textWidth(tt, 9.5, true) + 16, maxW);
  plan.addRect(lay::kTrunkX, fy - 8.5, pw, 17, 4, trunk, "", 0);
  plan.addText(lay::kTrunkX + 5, fy - 8.5, pw - 10, 17, tt, 9.5, true,
               theme::kWhite, LAlign::Center);
}

}  // namespace sig
