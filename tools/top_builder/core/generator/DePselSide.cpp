#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

constexpr double kSideGap = 14.0;
constexpr double kCompGap = 22.0;

struct Comp {
  QVector<int> members;
  double targetY = 0.0;
  double height = 0.0;
  double y0 = 0.0;
  int side = -1;
};

void bfsComponent(const Drawn& d, int start, QVector<int>& seen,
                  QVector<int>& members) {
  QVector<int> queue{start};
  seen[start] = 1;
  for (int qi = 0; qi < queue.size(); ++qi) {
    const int cur = queue[qi];
    members.append(cur);
    for (const EdgeLine& e : d.edges) {
      if (!e.apb) { continue; }
      int other = -1;
      if (e.from == cur) { other = e.to; }
      else if (e.to == cur) { other = e.from; }
      if (other < 0) { continue; }
      if (d.nodes[other].spine || seen[other]) { continue; }
      seen[other] = 1;
      queue.append(other);
    }
  }
}

void orderMembers(const Drawn& d, Comp& c) {
  const int m = c.members.size();
  QVector<int> lv = depFill(m, 0);
  for (int it = 0; it < m; ++it) {
    bool changed = false;
    for (const EdgeLine& e : d.edges) {
      if (!e.apb) { continue; }
      const int a = c.members.indexOf(e.from);
      const int b = c.members.indexOf(e.to);
      if (a < 0 || b < 0 || a == b) { continue; }
      if (lv[b] < lv[a] + 1) { lv[b] = lv[a] + 1; changed = true; }
    }
    if (!changed) { break; }
  }
  QVector<int> order = depNew<int>(m);
  for (int i = 0; i < m; ++i) { order[i] = i; }
  std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
    if (lv[a] != lv[b]) { return lv[a] < lv[b]; }
    return c.members[a] < c.members[b]; });
  QVector<int> sorted;
  for (int idx : order) { sorted.append(c.members[idx]); }
  c.members = sorted;
}

double targetYOf(const Drawn& d, const QVector<int>& members) {
  double sum = 0.0;
  int count = 0;
  for (const EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    const bool fromIn = members.contains(e.from);
    const bool toIn = members.contains(e.to);
    if (fromIn == toIn) { continue; }
    const NodeBox& sn = d.nodes[fromIn ? e.to : e.from];
    if (!sn.spine) { continue; }
    sum += sn.y + sn.h / 2.0;
    count += 1;
  }
  if (count == 0) { return (kTop + kBottom) / 2.0; }
  return sum / count;
}

void layoutColumn(Drawn& d, const QVector<Comp*>& comps) {
  double prevBottom = kTop - kCompGap;
  for (Comp* c : comps) {
    const double want = c->targetY - c->height / 2.0;
    c->y0 = std::max(std::max(want, prevBottom + kCompGap), kTop);
    prevBottom = c->y0 + c->height;
  }
  for (int i = comps.size() - 1; i >= 0; --i) {
    double limit = kBottom - comps[i]->height;
    if (i + 1 < comps.size()) {
      limit = comps[i + 1]->y0 - kCompGap - comps[i]->height;
    }
    comps[i]->y0 = std::min(comps[i]->y0, limit);
  }
  for (int i = 0; i < comps.size(); ++i) {
    double lo = kTop;
    if (i > 0) { lo = comps[i - 1]->y0 + comps[i - 1]->height + kCompGap; }
    comps[i]->y0 = std::max(comps[i]->y0, lo);
  }
  for (const Comp* c : comps) {
    double y = c->y0;
    for (int idx : c->members) {
      NodeBox& nb = d.nodes[idx];
      nb.side = c->side;
      nb.w = kSideW; nb.h = kBoxH;
      nb.x = c->side < 0 ? kLeftX : kRightX;
      nb.y = y;
      y += kBoxH + kSideGap;
    }
  }
}

}  // namespace

void placeSide(Drawn& d) {
  const int n = d.nodes.size();
  QVector<int> seen = depFill(n, 0);
  QVector<Comp> comps;
  for (int i = 0; i < n; ++i) {
    if (d.nodes[i].spine || seen[i]) { continue; }
    Comp c;
    bfsComponent(d, i, seen, c.members);
    orderMembers(d, c);
    c.targetY = targetYOf(d, c.members);
    const int m = c.members.size();
    c.height = m * kBoxH + (m - 1) * kSideGap;
    comps.append(c);  }
  if (comps.isEmpty()) { return; }
  std::stable_sort(comps.begin(), comps.end(),
                   [](const Comp& a, const Comp& b) {
                     return a.targetY < b.targetY; });
  QVector<Comp*> leftCol;
  QVector<Comp*> rightCol;
  double used = 0.0;
  for (Comp& c : comps) {
    double need = c.height + (used > 0.0 ? kCompGap : 0.0);
    if (used + need <= kBottom - kTop) {
      c.side = -1;
      used += need;
      leftCol.append(&c);
      continue;
    }
    c.side = 1;
    rightCol.append(&c);
  }
  layoutColumn(d, leftCol);
  layoutColumn(d, rightCol);
}

}  // namespace dsvg
}  // namespace top
