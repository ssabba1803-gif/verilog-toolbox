#include <algorithm>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {
namespace {
void drawWire(std::string& o, const SideRow& row, int side, bool active,
              bool bus, double start, double end) {
  const char* c = active ? "#7C3AED" : arrowColor(side);
  const double base = bus ? 3.4 : 1.8;
  const double sw = active ? base + 1.2 : base;
  if (active) { haloH(o, start, end, row.cy, bus ? 12.0 : 9.5); }
  arrowH(o, start, end, row.cy, c, sw);
  if (!bus) { return; }
  const double mid = (start + end) / 2.0;
  slashH(o, mid, row.cy, c);
  if (row.rowH < 18.0) { return; }
  const double bfs = std::max(8.0, std::min(10.5, row.rowH * 0.34));
  text(o, mid, row.cy + 9.5, "middle", bfs, "#334155", true,
       busLabel(*row.p));
}

void drawNet(std::string& o, const SideRow& row, double start, double end) {
  if (!row.showNet || row.p->topNetName.empty()) { return; }
  const double nfs = std::max(6.5, std::min(10.0, row.rowH * 0.36));
  text(o, (start + end) / 2.0, row.cy - 4.5, "middle", nfs, "#64748B",
       false, cutText(row.p->topNetName, 20));
}
}  // namespace

void appendSide(std::string& o, const ModuleInfo& m, int side,
                const BlockDiagramOptions& opt) {
  const bool hasInout = !portsOfSide(m, 2).empty();
  const double top = kBoxY + kTitleH;
  const double bottom = kBoxY + kBoxH - (hasInout ? 22.0 : 8.0);
  const SideLayout lay = layoutSide(portsOfSide(m, side), top, bottom - top);
  const PortInfo* act = activeOf(m, opt);
  const double edge = side == 0 ? kBoxX : kBoxX + kBoxW;
  const double start = side == 0 ? kLeftStart : edge;
  const double endFull = side == 0 ? edge : kRightEnd;
  const double pillX = side == 0 ? kLeftX : kRightX;
  for (const SideRow& row : lay.rows) {
    const bool active = row.p == act;
    const bool warn = opt.showWarnings && hasIssue(*row.p);
    const std::string pt = row.showPill ? pillText(*row.p) : "";
    const double end = (side == 0 || !pt.empty()) ? endFull : edge + 84.0;
    drawWire(o, row, side, active, isBus(*row.p), start, end);
    drawNet(o, row, start, end);
    if (!pt.empty() && row.showPill) {
      const double h = std::max(8.0, std::min(kPillH, row.rowH - 3.0));
      const double pfs = std::max(5.5, std::min(11.5, h * 0.55));
      pill(o, pillX, row.cy, h, cutText(pt, 18), side, pfs, active);
    }
    const double inset = warn ? 20.0 : 10.0;
    const double tx = side == 0 ? kBoxX + inset : kBoxX + kBoxW - inset;
    const char* ink = active ? "#5B21B6" : "#1E293B";
    text(o, tx, row.cy + row.font * 0.36,
         side == 0 ? "start" : "end", row.font, ink, active,
         portLabel(*row.p));
    if (!warn) { continue; }
    const double bx = side == 0 ? kBoxX + 9.5 : kBoxX + kBoxW - 9.5;
    warnBadge(o, bx, row.cy);
  }
}

}  // namespace bd
}  // namespace vpe
