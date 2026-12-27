#pragma once
#include <QString>
#include "types/TbTypes.h"

namespace tb {

// Port Extractor가 저장한 5열 Ports .xlsx(Direction | Bit Depth | Signal Name
// | Top Net Name | Top Type)에서 포트 목록을 읽는다.
bool parseXlsxFile(const QString& path, TbDesign& out, QString& error);

}  // namespace tb
