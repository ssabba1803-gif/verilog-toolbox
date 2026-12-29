#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// Top Net Name이 NO_PORT 표기("-" 또는 "NO_PORT")인가.
bool isNoPortToken(const QString& text);

// 매크로 조건 열(USE_FPGA 등) 값을 4상태(NC · NO_PORT · 넷 이름 · 빈칸)로
// 정규화한다. 기본 넷과 같은 넷 이름은 분기 없음(빈 조건)으로 본다.
bool checkCond(InputRow& row, const QString& file,
               QVector<SourceError>& errors);

}  // namespace top
