#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

struct Key {
  double bary = 0.0;
  int oldRow = 0;
  int idx = 0;
};

double barycenter(const Drawn& d, int node, int col, int* count) {
  double sum = 0.0;
  int c = 0;
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { continue; }
    int other = -1;
    if (e.from == node) { other = e.to; }
    else if (e.to == node) { other = e.from; }
    if (other < 0 || d.nodes[other].zone != 1) { continue; }
    if (d.nodes[other].layer != col) { continue; }
    sum += d.nodes[other].row;
    c += 1;
  }
  *count = c;
  return c > 0 ? sum / static_cast<double>(c) : 0.0;
}

// 이웃 열의 높이(barycenter) 기준 정렬로 선 교차를 줄인다.
void sortColumn(Drawn& d, QVector<int>& col, int refCol) {
  QVector<Key> keys;
  for (int idx : col) {
    int cnt = 0;
    const double b = barycenter(d, idx, refCol, &cnt);
    Key k;
    k.bary = cnt > 0 ? b : static_cast<double>(d.nodes[idx].row);
    k.oldRow = d.nodes[idx].row;
    k.idx = idx;
    keys.append(k);
  }
  std::stable_sort(keys.begin(), keys.end(),
                   [](const Key& a, const Key& b) {
                     if (a.bary != b.bary) { return a.bary < b.bary; }
                     return a.oldRow < b.oldRow;
                   });
  col.clear();
  for (int r = 0; r < keys.size(); ++r) {
    col.append(keys[r].idx);
    d.nodes[keys[r].idx].row = r;
  }
}

void orderColumns(Drawn& d, QVector<QVector<int>>& cols) {
  for (int pass = 0; pass < 3; ++pass) {
    const bool fwd = (pass % 2) == 0;
    for (int step = 0; step < cols.size(); ++step) {
      const int c = fwd ? step : cols.size() - 1 - step;
      const int ref = fwd ? c - 1 : c + 1;
      if (ref < 0 || ref >= cols.size()) { continue; }
      sortColumn(d, cols[c], ref);
    }
  }
}

void placeGeometry(Drawn& d, const QVector<QVector<int>>& cols) {
  int maxRows = 1;
  for (const QVector<int>& col : cols) {
    maxRows = std::max(maxRows, static_cast<int>(col.size()));
  }
  const double totalH = maxRows * kBoxH + (maxRows - 1) * kRowGap;
  bool any = false;
  for (int c = 0; c < cols.size(); ++c) {
    const int cnt = cols[c].size();
    if (cnt == 0) { continue; }
    any = true;
    const double colH = cnt * kBoxH + (cnt - 1) * kRowGap;
    const double y0 = d.pipeTop + (totalH - colH) / 2.0;
    const double x = kLeft + c * (kBoxW + kColGap);
    for (int r = 0; r < cnt; ++r) {
      NodeBox& nb = d.nodes[cols[c][r]];
      nb.x = x;
      nb.y = y0 + r * (kBoxH + kRowGap);
      nb.w = kBoxW;
      nb.h = kBoxH;
    }
  }
  d.pipeBottom = any ? d.pipeTop + totalH : d.pipeTop;
}

}  // namespace

void placeColumns(Drawn& d) {
  classifyZones(d);
  for (const EdgeLine& e : d.edges) {
    if (e.apb) { d.hasBus = true; }
  }
  d.pipeTop = d.hasBus ? kPipeTop : kTitleH + 26.0;
  assignLayers(d);
  int maxL = 0;
  for (const NodeBox& nb : d.nodes) {
    if (nb.zone == 1) { maxL = std::max(maxL, nb.layer); }
  }
  QVector<QVector<int>> cols = depNew<QVector<int>>(maxL + 1);
  for (int i = 0; i < d.nodes.size(); ++i) {
    if (d.nodes[i].zone == 1) { cols[d.nodes[i].layer].append(i); }
  }
  for (QVector<int>& col : cols) {
    for (int r = 0; r < col.size(); ++r) { d.nodes[col[r]].row = r; }
  }
  orderColumns(d, cols);
  placeGeometry(d, cols);
}

}  // namespace dsvg
}  // namespace top
