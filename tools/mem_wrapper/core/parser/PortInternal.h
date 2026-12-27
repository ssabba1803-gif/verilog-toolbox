#pragma once
#include <QVector>
#include "roles/RoleTable.h"
#include "types/MemTypes.h"

namespace mem {
namespace portdetail {

bool parseBasic(const Design& d, const QString& file,
                QVector<MemPort>& out, QVector<SourceError>& errors);

// 빈 Role/IP Port를 Role 표 순서대로(방향·폭 일치 우선) 자동 매핑한다.
void assignAuto(QVector<MemPort>& ports, const QVector<RoleDef>& roles,
                const Config& cfg);

}  // namespace portdetail
}  // namespace mem
