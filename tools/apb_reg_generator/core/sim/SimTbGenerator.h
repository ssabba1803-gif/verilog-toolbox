#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb {
namespace sim {

// RtlDesign으로 비트 단위 자동 검사 테스트벤치(Verilog-2001)를 만든다.
// 리셋, walking-1/walking-0, PSTRB 레인 마스크, RO(input 포함) 보호를
// 확인하고 APB_SIM_PASS / APB_SIM_FAIL / APB_SIM_RESULT를 출력한다.
QString buildBitTestbench(const RtlDesign& design, const QString& moduleName);

}  // namespace sim
}  // namespace apb
