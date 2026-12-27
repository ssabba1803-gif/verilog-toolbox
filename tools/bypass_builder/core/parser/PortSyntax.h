#pragma once
#include "types/BypassTypes.h"

namespace bypass {

// Bit Depth 원문을 Verilog 폭 범위로: "" (1비트) / "[7:0]" / "[WIDTH-1:0]".
QString widthRangeText(const BypassPort& port);

// 포트 한 줄(쉼표 없음): "input [7:0] din" / "output ready".
QString portDeclText(const BypassPort& port);

// 복제 수 식: "8", "WIDTH", "(WIDTH+1)".
QString replicationCount(const BypassPort& port);

}  // namespace bypass
