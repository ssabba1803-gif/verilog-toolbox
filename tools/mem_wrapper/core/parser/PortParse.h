#pragma once
#include <QVector>
#include "types/MemTypes.h"

namespace mem {

// Ports 시트 원문 행을 검사하고 Role/IP Port를 확정한다.
// 빈 Role은 Role 표 순서대로 자동 매핑한다.
bool resolvePorts(const Design& d, const Config& cfg, const QString& file,
                  QVector<MemPort>& out, QVector<SourceError>& errors);

}  // namespace mem
