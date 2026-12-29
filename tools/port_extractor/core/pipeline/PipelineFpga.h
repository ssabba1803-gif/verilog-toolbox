#pragma once
#include <string>
#include "../parser/Frontend.h"
#include "../reader/InputPreparer.h"
#include "../types/ExtractResult.h"

namespace vpe {
namespace pipeline {

// USE_FPGA를 정의한 두 번째 패스로 모듈 포트를 비교해, ON에서 사라지는
// 포트(ASIC_ONLY: MS_ctrl · LE_ctrl 등)에 USE_FPGA="NO_PORT"를 표시한다.
void applyUseFpgaModulePass(const PreparedInputs& prep, Frontend& frontend,
                            ExtractResult& res);

}  // namespace pipeline
}  // namespace vpe
