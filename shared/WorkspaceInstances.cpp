#include "WorkspaceInstances.h"
#include <QJsonObject>
#include "WorkspaceGuard.h"

namespace toolbox {
namespace {

int clampCount(int count) {
  if (count < 1) { return 1; }
  if (count > kMaxTopInstances) { return kMaxTopInstances; }
  return count;
}

}  // namespace

QJsonArray topInstancesToJson(const QVector<TopInstanceEntry>& entries) {
  QJsonArray arr;
  for (int i = 0; i < entries.size() && i < kMaxTopInstanceEntries; ++i) {
    const TopInstanceEntry& e = entries.at(i);
    QJsonObject o;
    o.insert("file", e.file);
    o.insert("count", clampCount(e.count));
    QJsonArray names;
    for (int n = 0; n < e.names.size() && n < kMaxTopInstances; ++n) {
      names.append(e.names.at(n));
    }
    o.insert("names", names);
    o.insert("autoNumber", e.autoNumber);
    o.insert("shareClockReset", e.shareClockReset);
    o.insert("bypass", e.bypass);
    arr.append(o);
  }
  return arr;
}

bool topInstancesFromJson(const QJsonValue& value,
                          QVector<TopInstanceEntry>& out, QString& error) {
  out.clear();
  if (value.isUndefined() || value.isNull()) { return true; }
  if (!value.isArray()) { return true; }  // 예전/손상 값은 설정 없음으로.
  const QJsonArray arr = value.toArray();
  for (int i = 0; i < arr.size() && i < kMaxTopInstanceEntries; ++i) {
    const QJsonObject o = arr.at(i).toObject();
    TopInstanceEntry e;
    e.file = o.value("file").toString().trimmed();
    if (e.file.isEmpty() || e.file.size() > 260) { continue; }
    if (hasUnsafeControlChars(e.file)) {
      error = QStringLiteral("작업 파일에 제어문자가 포함된 값이 있습니다.");
      return false;
    }
    e.count = clampCount(static_cast<int>(o.value("count").toDouble(1.0)));
    const QJsonArray names = o.value("names").toArray();
    bool bad = false;
    for (int n = 0; n < names.size() && n < kMaxTopInstances; ++n) {
      const QString nm = names.at(n).toString().trimmed();
      if (hasUnsafeControlChars(nm)) { bad = true; break; }
      e.names << (nm.size() > 260 ? nm.left(260) : nm);
    }
    if (bad) {
      error = QStringLiteral("작업 파일에 제어문자가 포함된 값이 있습니다.");
      return false;
    }
    e.autoNumber = o.value("autoNumber").toBool(false);
    e.shareClockReset = o.value("shareClockReset").toBool(true);
    e.bypass = o.value("bypass").toBool(false);
    out.append(e);
  }
  return true;
}

}  // namespace toolbox
