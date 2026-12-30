#include <QHash>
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

void addEdges(Drawn& d, const QHash<QString, int>& idx,
              const DePselSignal& s) {
  QStringList fromIds;
  QStringList toIds;
  if (s.topType == QLatin1String("input")) { fromIds << "@TOP_IN"; }
  else { fromIds = s.drivers; }
  if (s.topType == QLatin1String("output")) { toIds << "@TOP_OUT"; }
  else { toIds = s.loads; }
  if (s.unconnected || fromIds.isEmpty() || toIds.isEmpty()) {
    d.unconnNotes << s.name;
    return;
  }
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

}  // namespace

Drawn layoutDrawn(const DePselDiagram& dg, const QString& topName) {
  Drawn d;
  QHash<QString, int> idx;
  bool needIn = false;
  bool needOut = false;
  for (const DePselSignal& s : dg.links) {
    if (s.topType == QLatin1String("input")) { needIn = true; }
    if (s.topType == QLatin1String("output")) { needOut = true; }
  }
  if (needIn) { ensureNode(d, idx, "@TOP_IN", "TOP In", topName, true); }
  for (const DePselModule& m : dg.modules) {
    if (!m.connected) { continue; }
    ensureNode(d, idx, m.instance, m.instance, m.moduleName, false);
  }
  if (needOut) { ensureNode(d, idx, "@TOP_OUT", "TOP Out", topName, true); }
  for (const DePselSignal& s : dg.links) { addEdges(d, idx, s); }
  for (const QString& u : dg.unconnected) { d.unconnNotes << u; }
  placeColumns(d);
  placeBusZones(d);
  routeEdges(d);
  placeLabels(d);
  return d;
}

}  // namespace dsvg
}  // namespace top
