#pragma once
#include <string>
#include "SignalTypes.h"
#include "SliceRange.h"
#include "TraceTypes.h"

namespace sig {

double steadyNowMs();  // 단조 시계(ms) — 소요 시간 측정용

// 포트 끝점 하나로 추적 노드를 만든다. netWidth는 넷 전체 폭(bit).
TraceNode makeTraceNode(const PortEndpoint& ep, TraceRole role,
                        const SliceRange& epR, const SliceRange& req,
                        const std::string& net, int netWidth);

void pushTraceNode(TraceResult& out, const TraceNode& n);

}  // namespace sig
