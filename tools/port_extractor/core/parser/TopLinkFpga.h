#pragma once
#include "TopLinkSlang.h"

namespace vpe {

// Top.v에 USE_FPGA 분기가 있으면 USE_FPGA ON 두 번째 패스와 비교해
// 각 인스턴스 포트의 USE_FPGA 열 값(NO_PORT · NC · 넷 이름)을 채운다.
// 애매한 경우는 추측하지 않고 점검 경고만 남긴다.
void runFpgaCompare(TopSlangOutcome& sl, const TopSlangRequest& req);

}  // namespace vpe
