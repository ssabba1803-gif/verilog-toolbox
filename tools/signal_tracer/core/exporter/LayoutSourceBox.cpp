#include "LayoutInternal.h"
#include "TextMetrics.h"
#include "Theme.h"

namespace sig {

// 좌측 소스 상자(DRIVER / TOP IN): 태그 알약 + 인스턴스명 + 파일:줄 +
// 포트 라벨. 포트 라벨은 오른쪽 나가는 화살표 높이에 맞춰 오른쪽 정렬.
void drawSourceBox(LayoutPlan& plan, const Box& b, const TraceNode& n,
                   const std::string& tag) {
  std::string color = nodeColor(n);
  plan.addRect(b.x, b.y, b.w, b.h, 8, nodeFill(n), color, 1.5);
  double tw = textWidth(tag, 7.5, true) + 12;
  plan.addRect(b.x + 8, b.y + 7, tw, 14, 3, color, "", 0);
  plan.addText(b.x + 8, b.y + 7, tw, 14, tag, 7.5, true, theme::kWhite,
               LAlign::Center);
  bool tall = b.h >= 92;
  double cy = b.y + b.h / 2;
  if (tall) {
    plan.addText(b.x + 4, b.y + 25, b.w - 8, 15, leafName(n.instance),
                 12.5, true, theme::kText, LAlign::Center);
    plan.addText(b.x + 4, cy - 18, b.w - 8, 10, fileLineText(n), 8,
                 false, theme::kMuted, LAlign::Center);
  } else {
    plan.addText(b.x + 4, b.y + 22, b.w - 8, 11.5, leafName(n.instance),
                 9.5, true, theme::kText, LAlign::Center);
  }
  std::string pl = (n.role == TraceRole::Driver ? "out: " : "in: ") +
                   portTight(n);
  double ph = tall ? 14 : 11;
  plan.addText(b.x + 10, cy - ph / 2, b.w - 20, ph, pl,
               tall ? 8.5 : 7.5, true, color, LAlign::Right);
}

// 좌/우 열에 남는 항목이 있으면 "+N건 더" 안내를 슬롯 자리에 그린다.
void drawMoreSlot(LayoutPlan& plan, const Box& b, int moreCount) {
  plan.addText(b.x, b.y, b.w, b.h,
               "+" + std::to_string(moreCount) + "건 더 (요약표)", 8.5,
               false, theme::kMuted, LAlign::Center);
}

// Driver도 Load도 없을 때 빈 자리를 점선 안내 상자로 채운다.
void drawGhostBox(LayoutPlan& plan, const Box& b,
                  const std::string& title, const std::string& sub,
                  bool amber) {
  std::string color = amber ? theme::kAmber : theme::kMuted;
  std::string fill = amber ? theme::kAmberFill : theme::kWhite;
  plan.addRect(b.x, b.y, b.w, b.h, 8, fill, color, 1.3, true);
  plan.addText(b.x + 4, b.y + b.h / 2 - 16, b.w - 8, 16, title, 10.5, true,
               color, LAlign::Center);
  plan.addText(b.x + 4, b.y + b.h / 2 + 2, b.w - 8, 13, sub, 8.5, false,
               theme::kMuted, LAlign::Center);
}

}  // namespace sig
