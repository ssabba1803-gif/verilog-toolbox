#include "roles/RoleTable.h"
#include <QStringList>

namespace mem {

bool findRole(const QVector<RoleDef>& roles, const QString& name,
              RoleDef& out) {
  for (const RoleDef& r : roles) {
    if (name == QLatin1String(r.name)) {
      out = r;
      return true;
    }
  }
  return false;
}

int expectedWidth(const RoleDef& r, int addrWidth, int dataWidth) {
  if (r.widthKind == WidthKind::Addr) { return addrWidth; }
  if (r.widthKind == WidthKind::Data) { return dataWidth; }
  return 1;
}

QString roleListText(const QVector<RoleDef>& roles) {
  QStringList names;
  for (const RoleDef& r : roles) { names << QString::fromLatin1(r.name); }
  return names.join(QStringLiteral(", "));
}

const MemPort* portForRole(const QVector<MemPort>& ports,
                           const QString& role) {
  for (const MemPort& p : ports) {
    if (p.role == role) { return &p; }
  }
  return nullptr;
}

}  // namespace mem
