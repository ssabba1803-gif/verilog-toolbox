#pragma once
#include <QString>
#include <QVector>
#include "types/BypassTypes.h"

namespace bypass {

// 원본과 같은 파라미터·포트 선언/순서를 유지한 <모듈명>_bypass.v 코드를 만든다.
// assign 규칙은 rules 순서(원본 포트 순서)대로 넣는다.
QString generateBypassCode(const Design& design, const QVector<Rule>& rules);

}  // namespace bypass
