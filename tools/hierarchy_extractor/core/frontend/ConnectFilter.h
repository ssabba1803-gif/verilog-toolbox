#pragma once
#include "../types/ConnectTypes.h"

namespace hv {

// 같은 넷·같은 방향의 더 깊은 인스턴스 포트가 있으면 상위 모듈의 경계
// 포트(통과 포트)를 끝점 목록에서 뺀다. Driver/Load 중복·오탐을 막는다.
void filterPassThroughPorts(ConnectGraph& out);

}  // namespace hv
