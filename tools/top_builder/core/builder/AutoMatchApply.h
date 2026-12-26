#pragma once
#include "types/BuildResult.h"

namespace top {

// 읽어 둔 모듈에서 빈 Top Net Name/Top Type 행을 자동 매칭으로 채우고,
// 채운 행(또는 남은 빈칸 행)을 다시 행 규칙으로 검증해 res.errors에 반영한다.
void applyAutoMatchToBuild(BuildResult& res);

}  // namespace top
