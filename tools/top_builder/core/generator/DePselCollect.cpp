#include <QHash>
#include <QMap>
#include <algorithm>
#include "generator/DePselDiagram.h"

namespace top {
namespace {

// '_'로 나눈 토큰이 de 또는 de+숫자(de0, de1)일 때만 DE 신호로 본다.
// delay·mode·code·video_data 처럼 단어 안에 de가 낀 오탐을 막는다.
bool isDeToken(const QString& tok) {
  if (tok.size() < 2) { return false; }
  if (tok.at(0).toLower() != QLatin1Char('d') ||
      tok.at(1).toLower() != QLatin1Char('e')) {
    return false;
  }
  for (int i = 2; i < tok.size(); ++i) {
    const QChar c = tok.at(i);
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

bool hasDeToken(const QString& text) {
  const QStringList toks = text.split(QLatin1Char('_'));
  for (const QString& t : toks) {
    if (isDeToken(t)) { return true; }
  }
  return false;
}

bool scanKeys(const QString& text, bool* de, bool* apb) {
  bool hit = false;
  if (hasDeToken(text)) {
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
