#include <algorithm>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {
namespace {
void drawInoutWire(std::string& o, const PortInfo& p, double x, double y1,
                   double y2, bool active) {
  const char* c = active ? "#7C3AED" : arrowColor(2);
  const bool bus = isBus(p);
  const double base = bus ? 3.4 : 1.8;
  const double sw = active ? base + 1.2 : base;
  if (active) { haloV(o, x, y1, y2, bus ? 12.0 : 9.5); }
  arrowV(o, x, y1, y2, c, sw);
  if (!bus) { return; }
  slashV(o, x, (y1 + y2) / 2.0, c);
  text(o, x + 7.0, y1 + 11.0, "start", 9.5, "#334155", true, busLabel(p));
}
}  // namespace

void appendInouts(std::string& o, const ModuleInfo& m,
                  const BlockDiagramOptions& opt) {
  const std::vector<const PortInfo*> ports = portsOfSide(m, 2);
  const double n = static_cast<double>(ports.size());
  if (ports.empty()) { return; }
  const PortInfo* act = activeOf(m, opt);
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
    const bool active = &p == act;
    const bool warn = opt.showWarnings && hasIssue(p);
    const double x = x0 + gap * static_cast<double>(i);
    drawInoutWire(o, p, x, y1, y2, active);
    const std::string pt = pillText(p);
    if (pills && !pt.empty()) {
      pill(o, x - kPillW / 2.0, y2 + 21.0, kPillH, cutText(pt, 16), 2,
           11.0, active);
    }
    if (nets && !p.topNetName.empty()) {
      text(o, x + 7.0, y1 + 28.0, "start", 8.5, "#64748B", false,
           cutText(p.topNetName, 14));
    }
    const char* ink = active ? "#5B21B6" : "#1E293B";
    text(o, x, y1 - 8.0, "middle", fs, ink, active, portLabel(p));
    if (warn) { warnBadge(o, x - 8.0, y1 + 12.0); }
  }
}

}  // namespace bd
}  // namespace vpe
