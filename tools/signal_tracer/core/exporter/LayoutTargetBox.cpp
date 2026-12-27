#include "LayoutInternal.h"
#include "TextMetrics.h"
#include "Theme.h"

namespace sig {
namespace {

// 충분히 큰 상자(높이 56 이상): 이름·파일줄·포트 3줄 배치.
void drawTargetTall(LayoutPlan& plan, const Box& b, const TraceNode& n,
                    bool topOut) {
  std::string color = nodeColor(n);
  std::string title = topOut ? "Top Output: " + portTight(n)
                             : leafName(n.instance);
  plan.addText(b.x + 4, b.y + 20, b.w - 8, 15, title, 10.5, true,
               topOut ? theme::kLgRed : theme::kText, LAlign::Center);
  if (topOut) {
    plan.addText(b.x + 4, b.y + b.h - 21, b.w - 8, 13,
                 fileLineText(n) + " (외부 핀 출력)", 7.5, false,
                 theme::kMuted, LAlign::Center);
    return;
  }
  plan.addText(b.x + 4, b.y + 35, b.w - 8, 10, fileLineText(n), 7.5, false,
               theme::kMuted, LAlign::Center);
  plan.addText(b.x + 4, b.y + b.h - 19, b.w - 8, 13, "in: " + portTight(n),
               8.5, true, color, LAlign::Center);
}

// 중간 높이(44~56): 이름 + 포트 2줄.
void drawTargetMid(LayoutPlan& plan, const Box& b, const TraceNode& n,
                   bool topOut) {
  std::string color = nodeColor(n);
  std::string title = topOut ? "Top Output: " + portTight(n)
                             : leafName(n.instance);
  plan.addText(b.x + 4, b.y + 19, b.w - 8, 13, title, 9.5, true,
               topOut ? theme::kLgRed : theme::kText, LAlign::Center);
  if (topOut) { return; }
  plan.addText(b.x + 4, b.y + b.h - 15, b.w - 8, 12, "in: " + portTight(n),
               7.5, true, color, LAlign::Center);
}

// 아주 낮은 상자(44 미만): 태그와 이름을 한 줄에, 포트는 아래 한 줄.
void drawTargetMini(LayoutPlan& plan, const Box& b, const TraceNode& n,
                    const std::string& tag, double tagW, bool topOut) {
  std::string color = nodeColor(n);
  std::string title = topOut ? "Top Output: " + portTight(n)
                             : leafName(n.instance);
  double tx = b.x + 8 + tagW + 4;
  plan.addText(tx, b.y + 3, b.x + b.w - tx - 4, 12, title, 8.5, true,
               topOut ? theme::kLgRed : theme::kText);
  if (topOut) { return; }
  plan.addText(b.x + 4, b.y + b.h - 14, b.w - 8, 12, "in: " + portTight(n),
               7.5, true, color, LAlign::Center);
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
  if (b.h >= 56) { drawTargetTall(plan, b, n, topOut); return; }
  if (b.h >= 44) { drawTargetMid(plan, b, n, topOut); return; }
  drawTargetMini(plan, b, n, tag, tw, topOut);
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
