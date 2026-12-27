#pragma once
#include <QString>
#include <QVector>
#include "types/BypassTypes.h"

namespace bypass {

// Port Extractor 5열 또는 Bypass 6열 .xlsx에서 포트 목록을 읽는다.
// 파일 구조·셀 오류는 errors에 3단 오류로 담고 out은 비운다.
bool parseXlsxFile(const QString& path, Design& out,
                   QVector<SourceError>& errors);

}  // namespace bypass
