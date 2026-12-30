#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

int indexOfId(const Drawn& d, const QString& id) {
  for (int i = 0; i < d.nodes.size(); ++i) {
    if (d.nodes[i].id == id) { return i; }
  }
  return -1;
}

}  // namespace

// DE 연결이 전혀 없는 블록은 APB/PSEL 전용으로 분리한다.
// PSEL을 구동하면 zone 0(상단), PSEL 로드만이면 zone 2(하단).
void classifyZones(Drawn& d) {
  const int n = d.nodes.size();
  QVector<bool> hasDe = depFill(n, false);
  QVector<bool> drives = depFill(n, false);
  for (const EdgeLine& e : d.edges) {
    if (!e.apb) { hasDe[e.from] = true; hasDe[e.to] = true; }
    if (e.apb) { drives[e.from] = true; }
  }
  for (int i = 0; i < n; ++i) {
    NodeBox& nb = d.nodes[i];
    nb.zone = 1;
    if (nb.top || hasDe[i]) { continue; }
    nb.apbOnly = true;
    nb.zone = drives[i] ? 0 : 2;
  }
}

// BFS/최장 경로 레벨: TOP In = 0, 데이터 흐름 깊이 순으로 열 번호.
void assignLayers(Drawn& d) {
  const int n = d.nodes.size();
  const int topIn = indexOfId(d, QStringLiteral("@TOP_IN"));
  const int topOut = indexOfId(d, QStringLiteral("@TOP_OUT"));
  QVector<int> layer = depFill(n, 0);
  for (int it = 0; it < n; ++it) {
    bool changed = false;
    for (const EdgeLine& e : d.edges) {
      const NodeBox& a = d.nodes[e.from];
      const NodeBox& b = d.nodes[e.to];
      const bool de = !e.apb && e.from != e.to;
      const bool pipe = a.zone == 1 && b.zone == 1 &&
          e.to != topIn && e.from != topOut;
      if (!de || !pipe) { continue; }
      if (layer[e.to] < layer[e.from] + 1) {
        layer[e.to] = layer[e.from] + 1;
        changed = true;
      }
    }
    if (!changed) { break; }
  }
  for (int i = 0; i < n; ++i) {
    const bool src = layer[i] == 0 && i != topIn && !d.nodes[i].top;
    if (topIn >= 0 && d.nodes[i].zone == 1 && src) { layer[i] = 1; }
  }
  int maxL = 0;
  for (int i = 0; i < n; ++i) {
    if (d.nodes[i].zone == 1 && i != topOut) {
      maxL = std::max(maxL, layer[i]);
    }
  }
  if (topOut >= 0) { layer[topOut] = maxL + 1; }
  for (int i = 0; i < n; ++i) {
    if (d.nodes[i].zone == 1) { d.nodes[i].layer = layer[i]; }
  }
}

}  // namespace dsvg
}  // namespace top
