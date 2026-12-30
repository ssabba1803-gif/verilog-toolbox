#pragma once
#include <QString>
#include "types/StubTypes.h"

namespace stub {

// Verilog 원문에서 첫 번째 module의 헤더·포트·파라미터만 읽는다.
bool parseModule(const QString& text, StubDesign& out);

}  // namespace stub
