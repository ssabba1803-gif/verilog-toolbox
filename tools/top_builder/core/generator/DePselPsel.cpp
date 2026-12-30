#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

double slotX(const NodeBox& b, int total, int idx) {
  if (total <= 1) { return b.x + b.w / 2.0; }
  return b.x + b.w * (idx + 1.0) / (total + 1.0);
}

// 같은 열 위쪽 블록에 가리는 낙하 x인지: 그러면 옆 통로로 내려와
// 블록 왼쪽 면으로 들어가게 한다.
bool coveredAbove(const Drawn& d, int bi, double x) {
  const NodeBox& b = d.nodes[bi];
  for (int i = 0; i < d.nodes.size(); ++i) {
    const NodeBox& n = d.nodes[i];
    if (i == bi || n.zone != 1 || n.layer != b.layer) { continue; }
    if (n.y + n.h <= b.y && x >= n.x && x <= n.x + n.w) { return true; }
  }
  return false;
}

}  // namespace

// PSEL: 드라이버 → 상단 버스(척추 1줄) → 각 블록 위/아래로 짧게 낙하.
// 블록 수만큼 낙하 x가 자동으로 늘어나 8줄·9px 고정 제한이 없다.
void routePsel(Drawn& d) {
  if (!d.hasBus) { return; }
  const int n = d.nodes.size();
  QVector<int> outN = depFill(n, 0);
  QVector<int> inN = depFill(n, 0);
  QVector<int> outI = depFill(n, 0);
  QVector<int> inI = depFill(n, 0);
  for (const EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    outN[e.from] += 1;
    inN[e.to] += 1;
  }
  double railEnd = d.busX0;
  bool bottom = false;
  for (EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    const NodeBox& a = d.nodes[e.from];
    const NodeBox& b = d.nodes[e.to];
    const double dx = slotX(a, outN[e.from], outI[e.from]++);
    const double lx = slotX(b, inN[e.to], inI[e.to]++);
    // zone 0(상단) 블록은 아래 면, 파이프라인은 위 면에서 드라이브한다.
    const double dy = (a.zone == 1) ? a.y : a.y + a.h;
    const double ly = (b.zone == 0) ? b.y + b.h : b.y;
    e.arrow = (b.zone == 0) ? -1 : 1;
    e.dropFrom = 2;
    e.pts.clear();
    e.pts.append(QPointF(dx, dy));
    e.pts.append(QPointF(dx, d.busY));
    if (b.zone == 2) {
      e.pts.append(QPointF(d.trunkX, d.busY));
      e.pts.append(QPointF(d.trunkX, d.rowLineY));
      e.pts.append(QPointF(lx, d.rowLineY));
      e.pts.append(QPointF(lx, ly));
      e.dropFrom = 4;
      railEnd = std::max(railEnd, lx);
      bottom = true;
      continue;
    }
    if (b.zone == 1 && coveredAbove(d, e.to, lx)) {
      const double xg = b.x - kColGap / 2.0;
      const double my = b.y + b.h / 2.0;
      e.pts.append(QPointF(xg, d.busY));
      e.pts.append(QPointF(xg, my));
      e.pts.append(QPointF(b.x, my));
      e.arrow = 0;
      continue;
    }
    e.pts.append(QPointF(lx, d.busY));
    e.pts.append(QPointF(lx, ly));
  }
  d.hasBottomRail = bottom;
  d.railEndX = railEnd;
}

void routeEdges(Drawn& d) {
  routeDe(d);
  routePsel(d);
}

}  // namespace dsvg
}  // namespace top
