#pragma once
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// "연접 분해" 시트와 Top Type=concat 행을 대조해 [Excel 파일 수정] 오류를
// 모은다(상수 on output·Port Bits 합 불일치·Net Bits 빈 값·형식 오류).
void validateConcatRows(QVector<ModuleSource>& modules,
                        QVector<SourceError>& errors);

}  // namespace top
