#include <algorithm>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {
namespace {
std::string cut(const std::string& s, size_t n) {
  if (s.size() <= n) { return s; }
  return s.substr(0, n) + "\xE2\x80\xA6";
}

void appendSide(std::string& o, const ModuleInfo& m, int side) {
  const SideLayout lay = layoutSide(portsOfSide(m, side));
  const double edge = side == 0 ? kBoxX : kBoxX + kBoxW;
  const double start = side == 0 ? kLeftStart : edge;
  const double endFull = side == 0 ? edge : kRightEnd;
  const double pillX = side == 0 ? kLeftX : kRightX;
  for (const SideRow& row : lay.rows) {
    const std::string pt = row.showPill ? pillText(*row.p) : "";
    const double end = (side == 0 || !pt.empty()) ? endFull : edge + 84.0;
    arrowH(o, start, end, row.cy, arrowColor(side));
    if (!pt.empty() && row.showPill) {
      const double h = std::max(8.0, std::min(kPillH, row.rowH - 3.0));
      const double pfs = std::max(5.5, std::min(11.5, h * 0.55));
      pill(o, pillX, row.cy, h, cut(pt, 18), side, pfs);
    }
    if (row.showNet && !row.p->topNetName.empty()) {
      const double nfs = std::max(6.5, std::min(10.0, row.rowH * 0.36));
      const double nx = (start + endFull) / 2.0;
      text(o, nx, row.cy - 4.5, "middle", nfs, "#64748B", false,
           cut(row.p->topNetName, 20));
    }
    const double tx = side == 0 ? kBoxX + 10 : kBoxX + kBoxW - 10;
    text(o, tx, row.cy + row.font * 0.36,
         side == 0 ? "start" : "end", row.font, "#1E293B", false,
         portLabel(*row.p));
  }
}

void emitInouts(std::string& o, const ModuleInfo& m) {
  const std::vector<const PortInfo*> ports = portsOfSide(m, 2);
  const double n = static_cast<double>(ports.size());
  if (ports.empty()) { return; }
  const double gap = n <= 1 ? 0.0 : std::min(132.0, 216.0 / (n - 1.0));
  const double fs = n <= 1 ? 11.0
      : std::max(4.5, std::min(11.0, gap * 0.6));
  const double x0 = 360.0 - gap * (n - 1.0) / 2.0;
  const double y1 = kBoxY + kBoxH;
  const double y2 = y1 + 46.0;
  const bool pills = n <= 1 || gap >= 126.0;
  const bool nets = n <= 1 || gap >= 120.0;
  for (size_t i = 0; i < ports.size(); ++i) {
    const PortInfo& p = *ports[i];
    const double x = x0 + gap * static_cast<double>(i);
    arrowV(o, x, y1, y2, arrowColor(2));
    const std::string pt = pillText(p);
    if (pills && !pt.empty()) {
      pill(o, x - kPillW / 2.0, y2 + 21.0, kPillH, cut(pt, 16), 2, 11.0);
    }
    if (nets && !p.topNetName.empty()) {
      text(o, x + 7.0, y1 + 28.0, "start", 8.5, "#64748B", false,
           cut(p.topNetName, 14));
    }
    text(o, x, y1 - 8.0, "middle", fs, "#1E293B", false, portLabel(p));
  }
}

}  // namespace

void appendSides(std::string& o, const ModuleInfo& m) {
  appendSide(o, m, 0);
  appendSide(o, m, 1);
  emitInouts(o, m);
}

}  // namespace bd
}  // namespace vpe
