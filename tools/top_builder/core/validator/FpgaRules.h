#pragma once
#include <QString>
#include "types/TopModel.h"

namespace top {

// USE_FPGA 등 조건 열의 넷 이름이 기본 넷 + 1~4 (예: rstn1)인가.
// 그렇다면 그 이름은 Top Gen이 `ifdef USE_FPGA 안에서 만드는 1-FF 지연
// 복제 reg이므로 Top 넷 선언이 없어도 된다. digitOut에 1~4를 담는다.
bool isAutoResetReg(const InputRow& row, int* digitOut);

// 조건 열 값이 "ON 시 다른 넷 이름으로 연결"인가.
bool condConnectsNet(const InputRow& row);

}  // namespace top
