#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {

void placeSpine(Drawn& d) {
  const int n = d.nodes.size();
  QVector<bool> spine = depFill(n, false);
  for (int i = 0; i < n; ++i) {
    if (d.nodes[i].top) { spine[i] = true; }
  }
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    spine[e.from] = true;
    spine[e.to] = true;
  }
  int topIn = -1;
  int topOut = -1;
  for (int i = 0; i < n; ++i) {
    if (d.nodes[i].id == QLatin1String("@TOP_IN")) { topIn = i; }
    if (d.nodes[i].id == QLatin1String("@TOP_OUT")) { topOut = i; }
  }
  QVector<int> layer = depFill(n, 0);
  for (int it = 0; it < n; ++it) {
    bool changed = false;
    for (const EdgeLine& e : d.edges) {
      if (e.apb || e.from == e.to) { continue; }
      if (!spine[e.from] || !spine[e.to]) { continue; }
      if (e.to == topIn) { continue; }
      const int nl = layer[e.from] + 1;
      if (layer[e.to] < nl) {
        layer[e.to] = nl;
        changed = true;
      }
    }
    if (!changed) { break; }
  }
  if (topIn >= 0) { layer[topIn] = 0; }
  int maxL = 0;
  for (int i = 0; i < n; ++i) {
    if (!spine[i]) { continue; }
    if (i == topOut) { continue; }
    maxL = std::max(maxL, layer[i]);
  }
  if (topOut >= 0) { layer[topOut] = maxL + 1; }
  maxL = 0;
  int spineCount = 0;
  for (int i = 0; i < n; ++i) {
    if (!spine[i]) { continue; }
    d.nodes[i].spine = true;
    d.nodes[i].layer = layer[i];
    maxL = std::max(maxL, layer[i]);
    spineCount += 1;
  }
  if (spineCount == 0) { return; }
  const int rows = maxL + 1;
  const double avail = kBottom - kTop;
  double gap = rows > 1 ? (avail - rows * kBoxH) / (rows - 1) : 0.0;
  gap = std::min(74.0, std::max(22.0, gap));
  const double total = rows * kBoxH + (rows - 1) * gap;
  const double y0 = kTop + std::max(0.0, (avail - total) / 2.0);
  QVector<QVector<int>> line = depNew<QVector<int>>(rows);
  for (int i = 0; i < n; ++i) {
    if (spine[i]) { line[layer[i]].append(i); }
  }
  for (int r = 0; r < rows; ++r) {
    const QVector<int>& row = line[r];
    const int cnt = row.size();
    if (cnt == 0) { continue; }
    double w = kSpineW;
    const double rowGap = 28.0;
    const double maxSpan = 440.0;
    if (cnt > 1) {
      w = (maxSpan - rowGap * (cnt - 1)) / cnt;
      w = std::max(96.0, std::min(kSpineW, w));
    }
    const double totalW = cnt * w + (cnt - 1) * rowGap;
    const double x0 = kCenterX - totalW / 2.0;
    for (int k = 0; k < cnt; ++k) {
      NodeBox& nb = d.nodes[row[k]];
      nb.side = 0;
      nb.w = w;
      nb.h = kBoxH;
      nb.x = x0 + k * (w + rowGap);
      nb.y = y0 + r * (kBoxH + gap);
    }
  }
}

}  // namespace dsvg
}  // namespace top
