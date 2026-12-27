#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {

// 블록도 패널: 좌측 소스 -> 정션 트렁크 -> 우측 Load/Top Output.
void buildDiagram(LayoutPlan& plan, const SlideSpec& spec) {
  const TraceResult& r = spec.result;
  plan.addRect(lay::kPanelX, lay::kPanelY, lay::kPanelW, lay::kPanelH, 10,
               theme::kCard, theme::kPanelLine, 1);
  plan.addText(44, 102, 320, 16, r.topName + " (Top Hierarchy View)",
               10.5, true, theme::kMuted);
  std::string warn = joinWarnings(r.warnings);
  if (!warn.empty()) {
    plan.addText(360, 102, 316, 16, warn, 9, true, theme::kAmber,
                 LAlign::Right);
  }
  std::vector<const TraceNode*> left;
  std::vector<const TraceNode*> right;
  for (const auto& n : r.drivers) { left.push_back(&n); }
  for (const auto& n : r.topIns) { left.push_back(&n); }
  for (const auto& n : r.loads) { right.push_back(&n); }
  for (const auto& n : r.topOuts) { right.push_back(&n); }
  int nL = static_cast<int>(left.size());
  int nR = static_cast<int>(right.size());
  int lShown = nL > 3 ? 2 : nL;
  int rShown = nR > 5 ? 4 : nR;
  StackGeom gl = stackGeom(nL > 3 ? 3 : nL, 8, 118);
  StackGeom gr = stackGeom(nR > 5 ? 5 : nR, 6, 64);
  std::vector<Box> lbox;
  std::vector<Box> rbox;
  for (int i = 0; i < lShown; ++i) {
    lbox.push_back(Box{lay::kLeftX, gl.startY + i * (gl.boxH + gl.gap),
                       lay::kLeftW, gl.boxH});
  }
  for (int i = 0; i < rShown; ++i) {
    rbox.push_back(Box{lay::kRightX, gr.startY + i * (gr.boxH + gr.gap),
                       lay::kRightW, gr.boxH});
  }
  int nDrive = static_cast<int>(r.drivers.size());
  for (int i = 0; i < lShown; ++i) {
    bool drv = i < nDrive;
    std::string tag = drv && nDrive > 1 ? "DRIVER " + std::to_string(i + 1)
                                        : (drv ? "DRIVER" : "TOP IN");
    drawSourceBox(plan, lbox[i], *left[i], tag);
  }
  int nLoad = static_cast<int>(r.loads.size());
  for (int i = 0; i < rShown; ++i) {
    std::string tag = i < nLoad ? "LOAD " + std::to_string(i + 1)
                                : "TOP OUT";
    drawTargetBox(plan, rbox[i], *right[i], tag);
  }
  bool hasL = !lbox.empty();
  bool hasR = !rbox.empty();
  bool topOnly = r.drivers.empty() && !r.topIns.empty();
  std::string trunk = topOnly ? theme::kDriver : theme::kLgRed;
  for (const Box& b : lbox) {
    plan.addLine(b.x + b.w, b.y + b.h / 2, lay::kJunctionX, b.y + b.h / 2,
                 trunk, 2.0);
  }
  double topY = 1e9;
  double botY = -1e9;
  for (const Box& b : lbox) {
    double cy = b.y + b.h / 2;
    topY = cy < topY ? cy : topY;
    botY = cy > botY ? cy : botY;
  }
  for (const Box& b : rbox) {
    double cy = b.y + b.h / 2;
    topY = cy < topY ? cy : topY;
    botY = cy > botY ? cy : botY;
  }
  if (hasL && hasR) {
    drawConnectors(plan, r, rbox, right, lbox[0], topY, botY, trunk);
  }
  drawDiagramExtras(plan, r, gl, gr, lShown, rShown, hasL, hasR);
}

}  // namespace sig
