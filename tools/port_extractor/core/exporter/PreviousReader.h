#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "../types/PreviousPort.h"

namespace vpe {
// 이전 Excel 비교 읽기에서 허용하는 시트 최대 행(잘못된 파일의 행 폭주 방어).
inline constexpr uint32_t kPreviousReadRowCap = 20000;
bool readPreviousWorkbook(const std::string& path,
                          std::vector<PreviousPort>& out,
                          std::string& error);
}  // namespace vpe
