#include "diff/MapDiffInternal.h"
#include <QSet>
#include <algorithm>

namespace apb {
namespace mapdiff {
namespace {

QString rangeOf(const QSet<int>& values) {
  QList<int> sorted;
  for (const int v : values) { sorted.append(v); }
  std::sort(sorted.begin(), sorted.end());
  QStringList out;
  int i = 0;
  while (i < sorted.size()) {
    int j = i;
    while (j + 1 < sorted.size() && sorted[j + 1] == sorted[j] + 1) { ++j; }
    if (i == j) { out << QString::number(sorted[i]); }
    else { out << QString("%1:%2").arg(sorted[j]).arg(sorted[i]); }
    i = j + 1;
  }
  return out.join(", ");
}

}  // namespace

QString whereText(const SignalMap& s) {
  QSet<int> addrs;
  QSet<int> sigBits;
  for (auto it = s.bits.constBegin(); it != s.bits.constEnd(); ++it) {
    addrs.insert(it.value().addr);
    sigBits.insert(it.key());
  }
  return QString("I2C %1 [%2]").arg(rangeOf(addrs), rangeOf(sigBits));
}

QString accessText(const SignalMap& s) {
  QStringList names;
  for (const Access a : s.access) {
    const QString name = QString::fromLatin1(accessName(a));
    if (!names.contains(name)) { names << name; }
  }
  return names.join(", ");
}

QString resetText(const SignalMap& s) {
  QStringList values;
  for (const int v : s.resets) {
    const QString text = QString("0x") + QString("%1").arg(
        v & 0xFF, 2, 16, QLatin1Char('0')).toUpper();
    if (!values.contains(text)) { values << text; }
  }
  return values.join(", ");
}

QString labelFor(const QString& kind) {
  if (kind == "Added") { return QStringLiteral("추가"); }
  if (kind == "Removed") { return QStringLiteral("삭제"); }
  if (kind == "Moved") { return QStringLiteral("주소 이동"); }
  if (kind == "Access") { return QStringLiteral("속성 변경"); }
  if (kind == "Reset") { return QStringLiteral("리셋 변경"); }
  if (kind == "Direction") { return QStringLiteral("방향 변경"); }
  return kind;
}

QString markFor(const QString& kind) {
  if (kind == "Added") { return QStringLiteral("+"); }
  if (kind == "Removed") { return QStringLiteral("-"); }
  if (kind == "Moved") { return QStringLiteral("↔"); }
  if (kind == "Access") { return QStringLiteral("✎"); }
  if (kind == "Reset") { return QStringLiteral("⟲"); }
  if (kind == "Direction") { return QStringLiteral("⇄"); }
  return QLatin1String("?");
}

}  // namespace mapdiff
}  // namespace apb
