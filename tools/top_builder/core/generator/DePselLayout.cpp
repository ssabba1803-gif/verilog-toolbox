#include <QHash>
#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

int ensureNode(Drawn& d, QHash<QString, int>& idx, const QString& id,
               const QString& title, const QString& sub, bool isTop) {
  const auto it = idx.constFind(id);
  if (it != idx.constEnd()) { return it.value(); }
  NodeBox n;
  n.id = id;
  n.title = title;
  n.sub = sub;
  n.top = isTop;
  d.nodes.append(n);
  const int at = static_cast<int>(d.nodes.size()) - 1;
  idx.insert(id, at);
  return at;
}

double slotY(const NodeBox& n, int count, int i) {
  if (count <= 1) { return n.y + n.h / 2.0; }
  const double step = (n.h - 20.0) / static_cast<double>(count - 1);
  return n.y + 10.0 + step * static_cast<double>(i);
}

}  // namespace

Drawn layoutDrawn(const DePselDiagram& dg, const QString& topName) {
  Drawn d;
  QHash<QString, int> idx;
  bool needIn = false;
  bool needOut = false;
  for (const DePselSignal& s : dg.links) {
    if (s.topType == "input") { needIn = true; }
    if (s.topType == "output") { needOut = true; }
  }
  if (needIn) { ensureNode(d, idx, "@TOP_IN", "TOP In", topName, true); }
  for (const DePselModule& m : dg.modules) {
    if (!m.connected) { continue; }
    ensureNode(d, idx, m.instance, m.instance, m.moduleName, false);
  }
  if (needOut) { ensureNode(d, idx, "@TOP_OUT", "TOP Out", topName, true); }

  for (const DePselSignal& s : dg.links) {
    QStringList fromIds;
    QStringList toIds;
    if (s.topType == "input") { fromIds << "@TOP_IN"; }
    else { fromIds = s.drivers; }
    if (s.topType == "output") { toIds << "@TOP_OUT"; }
    else { toIds = s.loads; }
    const bool dangling = s.unconnected || fromIds.isEmpty() ||
        toIds.isEmpty();
    if (dangling) { d.unconnNotes << s.name; continue; }
    for (const QString& f : fromIds) {
      for (const QString& t : toIds) {
        const int fi = idx.value(f, -1);
        const int ti = idx.value(t, -1);
        if (fi < 0 || ti < 0) { continue; }
        EdgeLine e;
        e.from = fi;
        e.to = ti;
        e.label = s.name;
        e.apb = s.apb;
        e.multi = s.multi;
        e.fanout = s.fanout;
        d.edges.append(e);
      }
    }
  }
  for (const QString& u : dg.unconnected) { d.unconnNotes << u; }

  const int n = static_cast<int>(d.nodes.size());
  QVector<int> layer(n, 0);
  for (int it = 0; it < n; ++it) {
    bool changed = false;
    for (const EdgeLine& e : d.edges) {
      const int nl = layer[e.from] + 1;
      if (nl < n && layer[e.to] < nl) {
        layer[e.to] = nl;
        changed = true;
      }
    }
    if (!changed) { break; }
  }
  int maxL = 0;
  for (int i = 0; i < n; ++i) { maxL = std::max(maxL, layer[i]); }
  QVector<QVector<int>> cols(maxL + 1);
  for (int i = 0; i < n; ++i) { cols[layer[i]].append(i); }
  const double margin = 28.0;
  const double topY = 64.0;
  const double bottomY = kH - 48.0;
  const double boxH = 50.0;
  const double gapY = 14.0;
  const int colsN = maxL + 1;
  double boxW = 186.0;
  double stepX = 0.0;
  if (colsN > 1) {
    boxW = std::max(104.0, std::min(168.0,
        (kW - 2.0 * margin) / colsN - 36.0));
    stepX = (kW - 2.0 * margin - boxW) / (colsN - 1);
  }
  for (int c = 0; c <= maxL; ++c) {
    const QVector<int>& col = cols[c];
    const double cnt = static_cast<double>(col.size());
    const double total = cnt * boxH + (cnt - 1.0) * gapY;
    const double y0 = topY + std::max(0.0, (bottomY - topY - total) / 2.0);
    for (int k = 0; k < col.size(); ++k) {
      NodeBox& nb = d.nodes[col[k]];
      nb.layer = c;
      nb.w = boxW;
      nb.h = boxH;
      nb.x = colsN == 1 ? (kW - boxW) / 2.0 : margin + c * stepX;
      nb.y = y0 + static_cast<double>(k) * (boxH + gapY);
    }
  }
  QVector<int> outN(n, 0), inN(n, 0), outI(n, 0), inI(n, 0);
  for (const EdgeLine& e : d.edges) {
    outN[e.from] += 1;
    inN[e.to] += 1;
  }
  for (EdgeLine& e : d.edges) {
    const NodeBox& a = d.nodes[e.from];
    const NodeBox& b = d.nodes[e.to];
    e.x1 = a.x + a.w;
    e.y1 = slotY(a, outN[e.from], outI[e.from]++);
    e.x2 = b.x;
    e.y2 = slotY(b, inN[e.to], inI[e.to]++);
    double dx = std::max(30.0, std::abs(e.x2 - e.x1) * 0.45);
    if (e.x2 <= e.x1 + 4.0) { dx = 70.0; }
    e.c1x = e.x1 + dx;
    e.c2x = e.x2 - dx;
  }
  return d;
}

}  // namespace dsvg
}  // namespace top
