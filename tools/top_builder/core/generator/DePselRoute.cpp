#include <algorithm>
#include <cmath>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

double slotY(const NodeBox& b, int total, int idx) {
  if (total <= 1) { return b.y + b.h / 2.0; }
  const double step = std::min(14.0, (b.h - 22.0) / (total - 1));
  return b.y + b.h / 2.0 + (idx - (total - 1) / 2.0) * step;
}

// 인접 열: 열 사이 통로 안에서만 꺾는 직교(ㄱ자) Z 배선.
void routeAdjacent(Drawn& d, EdgeLine& e, double x1, double x2, double y1,
                   double y2, const QVector<int>& gapN, QVector<int>& gapI) {
  const int g = d.nodes[e.from].layer;
  const int lanes = std::max(1, gapN[g]);
  const int li = gapI[g]++;
  const double mid = (x1 + x2) / 2.0 +
      (li - (lanes - 1) / 2.0) * 6.0;
  const double m = std::max(x1 + 16.0, std::min(x2 - 16.0, mid));
  if (std::abs(y1 - y2) < 0.8) {
    e.pts.append(QPointF(x2, y2));
    return;
  }
  e.pts.append(QPointF(m, y1));
  e.pts.append(QPointF(m, y2));
  e.pts.append(QPointF(x2, y2));
}

// 여러 열을 건너뛰는 DE: 파이프라인 위쪽 통로(lane)로 우회한다.
void routeSkip(Drawn& d, EdgeLine& e, double x1, double x2, double y1,
               double y2, int lane) {
  const double laneY = d.pipeTop - 14.0 - lane * kLaneStep;
  e.pts.append(QPointF(x1 + 24.0, y1));
  e.pts.append(QPointF(x1 + 24.0, laneY));
  e.pts.append(QPointF(x2 - 24.0, laneY));
  e.pts.append(QPointF(x2 - 24.0, y2));
  e.pts.append(QPointF(x2, y2));
}

// 순환 등 뒤로 가는 예외 연결: 파이프라인 아래 통로로 우회한다.
void routeBack(Drawn& d, EdgeLine& e, double x1, double x2, double y1,
               double y2, int lane) {
  const double laneY = d.pipeBottom + 12.0 + lane * 7.0;
  e.pts.append(QPointF(x1 + 24.0, y1));
  e.pts.append(QPointF(x1 + 24.0, laneY));
  e.pts.append(QPointF(x2 - 24.0, laneY));
  e.pts.append(QPointF(x2 - 24.0, y2));
  e.pts.append(QPointF(x2, y2));
}

}  // namespace

void routeDe(Drawn& d) {
  const int n = d.nodes.size();
  QVector<int> outN = depFill(n, 0);
  QVector<int> inN = depFill(n, 0);
  QVector<int> outI = depFill(n, 0);
  QVector<int> inI = depFill(n, 0);
  QVector<int> gapN = depFill(n + 2, 0);
  QVector<int> gapI = depFill(n + 2, 0);
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    outN[e.from] += 1;
    inN[e.to] += 1;
    if (d.nodes[e.to].layer - d.nodes[e.from].layer == 1) {
      gapN[d.nodes[e.from].layer] += 1;
    }
  }
  int longI = 0;
  int backI = 0;
  for (EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    const NodeBox& a = d.nodes[e.from];
    const NodeBox& b = d.nodes[e.to];
    const double x1 = a.x + a.w;
    const double x2 = b.x;
    const double y1 = slotY(a, outN[e.from], outI[e.from]++);
    const double y2 = slotY(b, inN[e.to], inI[e.to]++);
    const int span = b.layer - a.layer;
    e.pts.clear();
    e.pts.append(QPointF(x1, y1));
    e.arrow = 0;
    if (span == 1) {
      routeAdjacent(d, e, x1, x2, y1, y2, gapN, gapI);
      continue;
    }
    if (span > 1) {
      routeSkip(d, e, x1, x2, y1, y2, longI % 6);
      longI += 1;
      continue;
    }
    routeBack(d, e, x1, x2, y1, y2, backI % 3);
    backI += 1;
  }
}

}  // namespace dsvg
}  // namespace top
