#include "parser/PortParse.h"
#include "parser/PortInternal.h"
#include "roles/RoleTable.h"

namespace mem {
namespace portdetail {

bool checkOne(const MemPort& p, const QVector<RoleDef>& roles,
              const Config& cfg, const QString& file,
              QStringList& used, QVector<SourceError>& errors) {
  if (p.role.isEmpty()) {
    errors << excelErr(file, p.excelRow, "D",
        QString("Role/IP Port가 비어 있고 자동 매핑할 수 없습니다."),
        "사용 가능한 Role/IP Port: " + roleListText(roles) +
            " 중 하나를 적으세요.");
    return false;
  }
  RoleDef rd;
  if (!findRole(roles, p.role, rd)) {
    errors << excelErr(file, p.excelRow, "D",
        QString("Role/IP Port '%1'은(는) %2에서 쓰지 않는 IP 포트입니다.")
            .arg(p.role, cfg.memoryType),
        "사용 가능한 Role/IP Port: " + roleListText(roles) + ".");
    return false;
  }
  bool ok = true;
  if (p.direction != QLatin1String(rd.dir)) {
    errors << excelErr(file, p.excelRow, "A",
        QString("Role '%1'은(는) %2 포트입니다.").arg(p.role,
            QLatin1String(rd.dir)),
        QString("Direction을 %1로 고치거나 Role/IP Port를 다시 지정하세요.")
            .arg(QLatin1String(rd.dir)));
    ok = false;
  }
  const int need = expectedWidth(rd, cfg.addrWidth, cfg.width);
  if (p.width != need) {
    errors << excelErr(file, p.excelRow, "B",
        QString("폭 불일치: '%1'은(는) %2비트여야 하는데 %3비트입니다.")
            .arg(p.role).arg(need).arg(p.width),
        QString("Bit Depth를 %1로 맞추세요.").arg(need));
    ok = false;
  }
  if (used.contains(p.role)) {
    errors << excelErr(file, p.excelRow, "D",
        QString("Role '%1'이(가) 두 번 매핑되었습니다.").arg(p.role),
        "같은 Role/IP Port는 한 포트에만 적으세요.");
    ok = false;
  }
  used << p.role;
  return ok;
}

}  // namespace portdetail

bool resolvePorts(const Design& d, const Config& cfg, const QString& file,
                  QVector<MemPort>& out, QVector<SourceError>& errors) {
  QVector<MemPort> ports;
  if (!portdetail::parseBasic(d, file, ports, errors)) { return false; }
  if (ports.isEmpty()) {
    errors << excelErr(file, 0, QString(),
        "Ports 시트에 포트가 한 개도 없습니다.",
        "Direction·Bit Depth·Signal Name·Role/IP Port를 채우세요.");
    return false;
  }
  const QVector<RoleDef>& roles = rolesFor(cfg.memoryType);
  portdetail::assignAuto(ports, roles, cfg);
  QStringList used;
  for (const MemPort& p : ports) {
    portdetail::checkOne(p, roles, cfg, file, used, errors);
  }
  for (const RoleDef& rd : roles) {
    if (!rd.required || used.contains(QLatin1String(rd.name))) { continue; }
    errors << excelErr(file, 0, QString(),
        QString("필수 Role '%1'이(가) Ports 시트에 없습니다.")
            .arg(QLatin1String(rd.name)),
        QString("Role/IP Port가 %1인 %2 포트를 추가하세요.")
            .arg(QLatin1String(rd.name), QLatin1String(rd.dir)));
  }
  out = ports;
  return errors.isEmpty();
}

}  // namespace mem
