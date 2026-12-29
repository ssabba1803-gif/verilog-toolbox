#include <algorithm>
#include <QList>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

constexpr double kLaneLeft = 286.0;
constexpr double kLaneRight = 611.0;
constexpr double kLaneStep = 9.0;
constexpr int kLanes = 8;
constexpr double kGutterLeft = 319.0;
constexpr double kGutterRight = 641.0;

double arcSign(double x1, bool leftUsed, bool rightUsed) {
  double sign = x1 <= kCenterX ? -1.0 : 1.0;
  if (sign < 0.0 && leftUsed && !rightUsed) { sign = 1.0; }
  if (sign > 0.0 && rightUsed && !leftUsed) { sign = -1.0; }
  return sign;
}

double nudgeY(double y, QList<double>& used) {
  double out = y;
  bool hit = true;
  int guard = 0;
  while (hit && guard < 40) {
    hit = false;
    for (double v : used) {
      if (std::abs(out - v) < 20.0) { out += 22.0; hit = true; }
    }
    guard += 1;
  }
  used.append(out);
  return out;
}

double slotOnSide(const NodeBox& b, int count, int i) {
  if (count <= 1) { return b.y + b.h / 2.0; }
  const double step = (b.h - 24.0) / (count - 1);
  return b.y + 12.0 + step * i;
}

double anchorX(const NodeBox& b, bool useLeft) {
  if (b.side < 0) { return b.x + b.w; }
  if (b.side > 0) { return b.x; }
  if (useLeft) { return b.x; }
  return b.x + b.w;
}

void routeDe(Drawn& d) {
  const int n = d.nodes.size();
  QVector<int> outN = depFill(n, 0);
  QVector<int> inN = depFill(n, 0);
  QVector<int> outI = depFill(n, 0);
  QVector<int> inI = depFill(n, 0);
  bool leftUsed = false;
  bool rightUsed = false;
  for (const NodeBox& b : d.nodes) {
    if (b.side < 0) { leftUsed = true; }
    if (b.side > 0) { rightUsed = true; }
  }
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    outN[e.from] += 1;
    inN[e.to] += 1;
  }
  for (EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    const NodeBox& a = d.nodes[e.from];
    const NodeBox& b = d.nodes[e.to];
    const int oi = outI[e.from]++;
    const int ii = inI[e.to]++;
    e.x1 = a.x + a.w * (oi + 1.0) / (outN[e.from] + 1.0);
    e.y1 = a.y + a.h;
    e.x2 = b.x + b.w * (ii + 1.0) / (inN[e.to] + 1.0);
    e.y2 = b.y;
    e.arrow = 0;
    const double span = e.y2 - e.y1;
    const int jump = b.layer - a.layer;
    if (jump > 1) {
      const double bulge = a.w / 2.0 + 46.0;
      const double sign = arcSign(e.x1, leftUsed, rightUsed);
      e.arc = true;
      e.c1x = e.x1 + sign * bulge;
      e.c1y = e.y1 + span * 0.35;
      e.c2x = e.x2 + sign * bulge;
      e.c2y = e.y2 - span * 0.35;
    } else {
      const double dy = std::max(20.0, std::min(52.0, span * 0.42));
      e.c1x = e.x1;
      e.c1y = e.y1 + dy;
      e.c2x = e.x2;
      e.c2y = e.y2 - dy;
    }
    e.lx = (e.x1 + 3.0 * e.c1x + 3.0 * e.c2x + e.x2) / 8.0;
    e.ly = (e.y1 + 3.0 * e.c1y + 3.0 * e.c2y + e.y2) / 8.0;
  }
}

void routeApb(Drawn& d) {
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
  int seqL = 0;
  int seqR = 0;
  int both = 0;
  QList<double> labL;
  QList<double> labR;
  for (EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    const NodeBox& a = d.nodes[e.from];
    const NodeBox& b = d.nodes[e.to];
    bool useLeft = a.side <= 0 && b.side <= 0;
    if (a.side > 0 || b.side > 0) { useLeft = false; }
    if (a.side == 0 && b.side == 0) {
      useLeft = (both % 2) == 0;
      both += 1;
    }
    const int oi = outI[e.from]++;
    const int ii = inI[e.to]++;
    e.y1 = slotOnSide(a, outN[e.from], oi);
    e.y2 = slotOnSide(b, inN[e.to], ii);
    e.x1 = anchorX(a, useLeft);
    e.x2 = anchorX(b, useLeft);
    e.arrow = (e.x2 <= b.x + 0.5) ? 1 : -1;
    const int seq = useLeft ? seqL++ : seqR++;
    const double base = useLeft ? kLaneLeft : kLaneRight;
    e.laneX = base + (seq % kLanes) * kLaneStep;
    e.lx = useLeft ? kGutterLeft : kGutterRight;
    if (useLeft) { e.ly = nudgeY(e.y2, labL); }
    else { e.ly = nudgeY(e.y2, labR); }
  }
}

}  // namespace

void routeEdges(Drawn& d) { routeDe(d); routeApb(d); }

}  // namespace dsvg
}  // namespace top
