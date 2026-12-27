#pragma once
#include <QVector>
#include "types/MemTypes.h"

namespace mem {

// 메모리 래퍼 Excel(.xlsx: Memory Config + Ports 시트)을 읽는다.
// 시트를 찾지 못했거나 깨진 파일이면 Excel 3단 오류를 errors에 담는다.
bool readXlsxDesign(const QString& path, Design& out,
                    QVector<SourceError>& errors);

}  // namespace mem
