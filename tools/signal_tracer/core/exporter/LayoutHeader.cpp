#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

// 상단 헤더: LG 레드 바, 캡션, 제목, 부제, 우측 배지, 구분선.
void buildHeader(LayoutPlan& plan, const SlideSpec& spec) {
  const TraceResult& r = spec.result;
  plan.addRect(0, 0, lay::kW, 5, 0, theme::kLgRed, "", 0);
  std::string cap = spec.caption.empty()
                        ? "SIGNAL TRACE | " + r.signal + " (4:3 PPT)"
                        : spec.caption;
  plan.addText(30, 14, 480, 12, cap, 10.5, true, theme::kLgRed);
  plan.addText(30, 30, 490, 32, "신호 연결도: " + signalTitle(r), 25, true,
               theme::kText);
  plan.addText(30, 64, 490, 16, subtitleText(r), 11.5, false,
               theme::kMuted);
  plan.addRect(540, 32, 150, 44, 6, theme::kWhite, theme::kLgRed, 1.5);
  plan.addText(540, 32, 150, 44, "슬라이스 · 계층 자동 추적", 10.5, true,
               theme::kLgRed, LAlign::Center);
  plan.addLine(30, 86, 690, 86, theme::kPanelLine, 1);
}

// 하단 푸터: 구분선, 제품명, 페이지 번호.
void buildFooter(LayoutPlan& plan, const SlideSpec& spec) {
  plan.addLine(30, 518, 690, 518, theme::kPanelLine, 0.8);
  plan.addText(30, 521, 400, 13,
               "verilog-toolbox · Signal Tracer (4:3 SVG · PPTX)", 8.5,
               false, theme::kMuted);
  plan.addText(560, 521, 130, 13,
               std::to_string(spec.page) + " / " +
                   std::to_string(spec.total),
               8.5, false, theme::kMuted, LAlign::Right);
}

}  // namespace sig
