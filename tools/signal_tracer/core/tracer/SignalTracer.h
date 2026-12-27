#pragma once
#include <string>
#include <vector>
#include "SignalTypes.h"
#include "TraceTypes.h"

namespace sig {

// 신호 하나만 추적하는 편의 함수 (인덱스 포함).
TraceResult traceSignal(const DesignGraph& g, const std::string& signal);

// 여러 신호를 인덱스 한 번으로 추적하고 구간별 시간을 돌려준다.
BatchResult traceSignals(const DesignGraph& g,
                         const std::vector<std::string>& names);

}  // namespace sig
