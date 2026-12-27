#pragma once
#include "types/BypassTypes.h"

namespace bypass {

// 포트 폭이 숫자 또는 파라미터 기본값으로 확정되면 true와 값을 돌려준다.
bool numericWidth(const Design& design, const BypassPort& port,
                  qlonglong& out);

// 빈 Bypass 칸의 기본값: 1비트는 1'b0, 넓으면 {W{1'b0}}.
QString zeroLiteralFor(const BypassPort& port);

}  // namespace bypass
