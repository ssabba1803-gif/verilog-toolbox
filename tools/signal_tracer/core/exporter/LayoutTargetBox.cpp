#include <algorithm>
#include "LayoutInternal.h"
#include "TextMetrics.h"
#include "Theme.h"

namespace sig {
namespace {

// TOP OUT: 태그 왼쪽 위 + 가운데 제목 + 아래 파일·줄(외부 핀 출력).
void drawTopOut(LayoutPlan& plan, const Box& b, const TraceNode& n,
                const std::string& tag, double tw) {
  std::string title = "Top Output: " + portTight(n);
  if (b.h >= 56) {
    plan.addText(b.x + 4, b.y + 20, b.w - 8, 15, title, 10.5, true,
                 theme::kLgRed, LAlign::Center);
    plan.addText(b.x + 4, b.y + b.h - 21, b.w - 8, 13,
                 fileLineText(n) + " (외부 핀 출력)", 7.5, false,
                 theme::kMuted, LAlign::Center);
    return;
  }
  if (b.h >= 44) {
    plan.addText(b.x + 4, b.y + 19, b.w - 8, 13, title, 9.5, true,
                 theme::kLgRed, LAlign::Center);
    return;
  }
  double tx = b.x + 8 + tw + 4;
  plan.addText(tx, b.y + 3, b.x + b.w - tx - 4, 12, title, 8.5, true,
               theme::kLgRed);
}

// LOAD: in: 포트 라벨을 왼쪽(화살표 진입점) 세로 중앙에 왼쪽 정렬로 붙이고,
// 태그·인스턴스명·파일줄은 그 오른쪽 영역에 세로 가운데로 쌓는다.
void drawLoad(LayoutPlan& plan, const Box& b, const TraceNode& n,
              double tw) {
  std::string color = nodeColor(n);
  double cy = b.y + b.h / 2;
  double lsize = b.h >= 56 ? 8.5 : 7.5;
  double lh = b.h >= 56 ? 14 : 12;
  std::string label = "in: " + portTight(n);
  double lw = std::min(textWidth(label, lsize, true), b.w * 0.52);
  plan.addText(b.x + 10, cy - lh / 2, lw + 2, lh, label, lsize, true, color,
               LAlign::Left);
  double rx = b.x + 10 + lw + 8;
  double minX = b.x + 8 + tw + 4;
  rx = rx < minX ? minX : rx;
  double rw = b.x + b.w - 6 - rx;
  if (rw < 20) { rx = minX; rw = b.x + b.w - 6 - rx; }
  double top = b.y + (b.h - 30) / 2;
  plan.addText(rx, top, rw, 14, leafName(n.instance), 9.5, true,
               theme::kText, LAlign::Center);
  plan.addText(rx, top + 16, rw, 10, fileLineText(n), 7.5, false,
               theme::kMuted, LAlign::Center);
}

}  // namespace

// 우측 대상 상자(LOAD / TOP OUT): 태그 알약은 항상 왼쪽 위에 둔다.
void drawTargetBox(LayoutPlan& plan, const Box& b, const TraceNode& n,
                   const std::string& tag) {
  std::string color = nodeColor(n);
  bool topOut = n.role == TraceRole::TopOut;
  plan.addRect(b.x, b.y, b.w, b.h, 8, nodeFill(n), color, 1.5, topOut);
  double tw = textWidth(tag, 7.5, true) + 12;
  double tagY = b.h < 44 ? 4 : 6;
  double tagH = b.h < 44 ? 11 : 13;
  plan.addRect(b.x + 8, b.y + tagY, tw, tagH, 3, color, "", 0);
  plan.addText(b.x + 8, b.y + tagY, tw, tagH, tag, 7.5, true, theme::kWhite,
               LAlign::Center);
  if (topOut) { drawTopOut(plan, b, n, tag, tw); return; }
  drawLoad(plan, b, n, tw);
}

std::string branchColor(const TraceNode& n, const std::string& trunk) {
  if (n.role == TraceRole::TopOut) { return theme::kLgRed; }
  if (n.role == TraceRole::Load && !n.fullBus) { return theme::kAmber; }
  return trunk;
}

std::string branchLabel(const TraceNode& n, const TraceResult& r) {
  if (n.role == TraceRole::TopOut) { return "assign (직결)"; }
  std::string sl = n.fullBus ? r.sliceText : n.slice;
  std::string s = n.topNet + sl;
  if (n.fullBus) { return s; }
  return s + " (" + std::to_string(n.width) + "-bit)";
}

}  // namespace sig
