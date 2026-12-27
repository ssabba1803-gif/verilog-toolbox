#pragma once
#include <QString>
#include "types/TbTypes.h"

namespace tb {

// Verilog(.v) 하나를 기존 vpe_core 파서로 분석해 최상위 모듈 포트를 얻는다.
bool parseVerilogFile(const QString& path, TbDesign& out, QString& error);

}  // namespace tb
