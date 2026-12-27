#pragma once
#include "../core/tracer/SignalTypes.h"

namespace demo {

// 시각 검수·단위 테스트 공용 합성 설계 (예시 이미지의 chip_top).
sig::DesignGraph buildDemoGraph();

// 데모 그래프에 포트 연결(엔드포인트)을 채운다.
void addDemoEndpoints(sig::DesignGraph& g);

// 헬퍼: 포트 연결 한 행 만들기.
sig::PortEndpoint demoEp(const char* inst, const char* mod, const char* file,
                         int line, const char* port, const char* slice,
                         sig::PortDir dir, const char* net);

}  // namespace demo
