#pragma once
#include <QVector>
#include "types/LintWarning.h"
#include "types/TopModel.h"
#include "validator/ClockResetNames.h"

namespace top {

// 명백한 실수 의심 항목을 조립을 막지 않는 경고(LintWarning)로 돌려준다.
QVector<LintWarning> checkClockResetLint(
    const QVector<ModuleSource>& modules);

}  // namespace top
