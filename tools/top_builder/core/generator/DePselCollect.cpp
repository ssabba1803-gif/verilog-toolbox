#include <QHash>
#include <QMap>
#include <algorithm>
#include "generator/DePselDiagram.h"

namespace top {
namespace {

bool scanKeys(const QString& text, bool* de, bool* apb) {
  bool hit = false;
  if (text.contains(QStringLiteral("de"), Qt::CaseInsensitive)) {
    *de = true;
    hit = true;
  }
  if (text.contains(QStringLiteral("psel"), Qt::CaseInsensitive)) {
    *apb = true;
    hit = true;
  }
  return hit;
}

QString netKeyOf(const InputRow& row) {
  if (!row.netBase.isEmpty()) { return row.netBase; }
  return row.topNet;
}

void appendUnique(QStringList& list, const QString& v) {
  if (!list.contains(v)) { list.append(v); }
}

int ensureModule(DePselDiagram& dg, const QString& instance,
                 const QString& moduleName) {
  for (int i = 0; i < dg.modules.size(); ++i) {
    if (dg.modules[i].instance == instance) { return i; }
  }
  DePselModule m;
  m.instance = instance;
  m.moduleName = moduleName;
  dg.modules.append(m);
  return static_cast<int>(dg.modules.size()) - 1;
}

struct Group {
  DePselSignal sig;
};

}  // namespace

DePselDiagram buildDePselDiagram(const QVector<ModuleSource>& modules) {
  DePselDiagram dg;
  QHash<QString, QString> modName;
  for (const ModuleSource& m : modules) {
    modName.insert(m.instanceName, m.moduleName);
  }
  QVector<Group> groups;
  QMap<QString, int> at;
  for (const ModuleSource& m : modules) {
    for (const InputRow& r : m.rows) {
      if (!r.valid) { continue; }
      bool de = false;
      bool apb = false;
      bool hit = scanKeys(r.signal, &de, &apb);
      if (scanKeys(netKeyOf(r), &de, &apb)) { hit = true; }
      if (scanKeys(r.topNet, &de, &apb)) { hit = true; }
      if (!hit) { continue; }
      if (r.isNc || r.isConst) {
        dg.unconnected.append(m.instanceName + "." + r.signal
                              + " (" + r.topNet + ")");
        dg.unconnCount += 1;
        continue;
      }
      if (!r.isNet) { continue; }
      const QString key = netKeyOf(r);
      int gi = at.value(key, -1);
      if (gi < 0) {
        Group g;
        g.sig.name = key;
        g.sig.width = r.bitDepth;
        g.sig.topType = r.topType;
        groups.append(g);
        gi = static_cast<int>(groups.size()) - 1;
        at.insert(key, gi);
      }
      Group& g = groups[gi];
      g.sig.de = g.sig.de || de;
      g.sig.apb = g.sig.apb || apb;
      if (g.sig.width.isEmpty()) { g.sig.width = r.bitDepth; }
      if (g.sig.topType.isEmpty()) { g.sig.topType = r.topType; }
      if (r.direction == "output") {
        appendUnique(g.sig.drivers, m.instanceName);
      } else {
        appendUnique(g.sig.loads, m.instanceName);
      }
    }
  }
  for (const Group& g : groups) {
    DePselSignal s = g.sig;
    const bool topIn = s.topType == "input";
    const bool topOut = s.topType == "output";
    const bool hasDriver = topIn || !s.drivers.isEmpty();
    const bool hasLoad = topOut || !s.loads.isEmpty();
    s.unconnected = !hasDriver || !hasLoad;
    const int nd = topIn ? 1 : static_cast<int>(s.drivers.size());
    const int nl = topOut ? 1 : static_cast<int>(s.loads.size());
    s.fanout = std::max(1, std::max(nd, nl));
    s.multi = s.drivers.size() > 1 || s.loads.size() > 1;
    if (s.de) { dg.deSignals += 1; }
    if (s.apb) { dg.apbSignals += 1; }
    if (s.multi) { dg.multiCount += 1; }
    if (s.unconnected) { dg.unconnCount += 1; }
    QStringList touched = s.drivers;
    for (const QString& l : s.loads) { appendUnique(touched, l); }
    for (const QString& inst : touched) {
      const int mi = ensureModule(dg, inst, modName.value(inst));
      DePselModule& md = dg.modules[mi];
      if (s.de) { md.deCount += 1; }
      if (s.apb) { md.apbCount += 1; }
      md.connected = true;
    }
    dg.links.append(s);
  }
  return dg;
}

}  // namespace top
