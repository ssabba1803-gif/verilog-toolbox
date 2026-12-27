#include "parser/PortInternal.h"

namespace mem {
namespace portdetail {

void assignAuto(QVector<MemPort>& ports, const QVector<RoleDef>& roles,
                const Config& cfg) {
  QStringList used;
  for (const MemPort& p : ports) {
    if (!p.role.isEmpty()) { used << p.role; }
  }
  for (MemPort& p : ports) {
    if (!p.role.isEmpty()) { continue; }
    const RoleDef* pick = nullptr;
    const RoleDef* fallback = nullptr;
    for (const RoleDef& rd : roles) {
      if (used.contains(QLatin1String(rd.name))) { continue; }
      if (p.direction != QLatin1String(rd.dir)) { continue; }
      if (fallback == nullptr) { fallback = &rd; }
      const int w = expectedWidth(rd, cfg.addrWidth, cfg.width);
      if (w == p.width) { pick = &rd; break; }
    }
    const RoleDef* chosen = pick != nullptr ? pick : fallback;
    if (chosen == nullptr) { continue; }
    p.role = QLatin1String(chosen->name);
    p.roleAuto = true;
    used << p.role;
  }
}

}  // namespace portdetail
}  // namespace mem
