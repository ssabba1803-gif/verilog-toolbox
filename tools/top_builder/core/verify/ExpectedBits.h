#pragma once
#include "verify/ExpectedTable.h"

namespace top::verify {

// 행 하나의 기대 비트 배열(네트/슬라이스/연접/상수)을 채운다.
// 폭을 읽을 수 없으면 false.
bool fillExpectedBits(ExpPort& port, const ModuleSource& module,
                      const InputRow& row);

}  // namespace top::verify
