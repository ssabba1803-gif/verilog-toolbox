#pragma once
#include "types/BypassTypes.h"

namespace bypass {

// output 포트의 Bypass 칸을 해석·검증해 rules에 규칙을 담는다.
// input 행에 값이 있거나 잘못된 포트·상수·폭은 errors에 3단 오류로 담는다.
bool resolveRules(const Design& design, QVector<Rule>& rules,
                  QVector<SourceError>& errors);

}  // namespace bypass
