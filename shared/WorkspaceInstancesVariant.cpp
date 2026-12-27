#include "WorkspaceInstances.h"
#include <QVariantMap>

namespace toolbox {
namespace {

QString safeTrimmed(const QVariant& v) {
  QString s = v.toString().trimmed();
  if (s.size() > 260) { s.truncate(260); }
  return s;
}

int clampCount(int count) {
  if (count < 1) { return 1; }
  if (count > kMaxTopInstances) { return kMaxTopInstances; }
  return count;
}

}  // namespace

QVariantList topInstancesToVariant(
    const QVector<TopInstanceEntry>& entries) {
  QVariantList out;
  for (const TopInstanceEntry& e : entries) {
    QVariantMap m;
    m.insert("file", e.file);
    m.insert("count", clampCount(e.count));
    m.insert("names", e.names);
    m.insert("autoNumber", e.autoNumber);
    m.insert("shareClockReset", e.shareClockReset);
    m.insert("bypass", e.bypass);
    out.append(m);
  }
  return out;
}

QVector<TopInstanceEntry> topInstancesFromVariant(const QVariantList& list) {
  QVector<TopInstanceEntry> out;
  for (int i = 0; i < list.size() && i < kMaxTopInstanceEntries; ++i) {
    const QVariantMap m = list.at(i).toMap();
    TopInstanceEntry e;
    e.file = safeTrimmed(m.value("file"));
    if (e.file.isEmpty()) { continue; }
    e.count = clampCount(m.value("count").toInt());
    const QStringList names = m.value("names").toStringList();
    for (int n = 0; n < names.size() && n < kMaxTopInstances; ++n) {
      e.names << safeTrimmed(names.at(n));
    }
    e.autoNumber = m.value("autoNumber").toBool();
    e.shareClockReset = m.value("shareClockReset", true).toBool();
    e.bypass = m.value("bypass", false).toBool();
    out.append(e);
  }
  return out;
}

}  // namespace toolbox
