#pragma once
#include <string>
#include "../reader/InputPreparer.h"
#include <vector>
#include "../types/Diagnostic.h"

namespace vpe {

// 소스 파일 하나에서 `ifdef/`ifndef/`elsif 지시문을 찾아, USE_FPGA와
// 대표 include guard를 뺀 나머지를 점검(!) 경고로 diagnostics에 더한다.
void addMacroDirectiveWarnings(const std::string& filePath,
                               const std::string& text,
                               std::vector<Diagnostic>& out);

// 입력으로 준 모든 원본 소스에 대해 위 경고를 모은다.
void addMacroWarnings(const PreparedInputs& prep,
                      std::vector<Diagnostic>& out);

}  // namespace vpe
