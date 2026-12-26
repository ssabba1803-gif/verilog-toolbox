#include "parser/SheetPick.h"

namespace top {

QString pickPortsSheet(const QStringList& names) {
  if (names.contains(QStringLiteral("Ports"))) { return QString("Ports"); }
  QStringList prefixed;
  for (const QString& name : names) {
    if (name.startsWith(QStringLiteral("Ports_"))) { prefixed.append(name); }
  }
  prefixed.sort();
  if (prefixed.isEmpty()) { return QString(); }
  return prefixed.first();
}

}  // namespace top
