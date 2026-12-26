#pragma once
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// 모듈 파일 안의 Signal Name 중복과, 같은 모듈명을 쓰는 su 파일들
// (예: su1_fifo, su2_fifo) 사이의 포트 목록 불일치를 검사한다.
void checkModuleSignals(const QVector<ModuleSource>& modules,
                        QVector<SourceError>& errors);

}  // namespace top
