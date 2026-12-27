#pragma once
#include <QVector>
#include "types/BuildResult.h"
#include "types/TopModel.h"

namespace top {

// 파일별 모듈 정의에서 Top Net Name/Top Type이 둘 다 빈 행을 자동 매칭으로
// 채우고, 채운 행(또는 남은 빈칸 행)을 다시 행 규칙으로 검증해
// res.errors에 반영한다.
void applyAutoMatchToModules(QVector<ModuleSource>& defs, BuildResult& res);

}  // namespace top
