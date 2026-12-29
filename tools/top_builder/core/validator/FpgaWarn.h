#pragma once
#include <QVector>
#include "types/LintWarning.h"
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {

// USE_FPGA 외 매크로 열(USE_DDR 등) 사용과 리셋 복제 클록 모호성을
// 차단하지 않는 점검(!) 경고로 돌려준다.
QVector<LintWarning> checkFpgaWarnings(const QVector<ModuleSource>& modules,
                                       const QVector<NetInfo>& nets);

}  // namespace top
