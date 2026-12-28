#pragma once
#include <string>
#include <vector>
#include "ExcelBook.h"

namespace vpe {
bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error);

// 검증용: .xlsx의 지정 시트에서 rowNumber(1-based) 행의 1..6열 값을 읽는다.
// 비어 있는 셀은 빈 문자열로 채워 최대 6개를 out에 돌려준다.
bool readPortsSheetRow(const std::string& path, const std::string& sheetName,
                       unsigned int rowNumber, std::vector<std::string>& out,
                       std::string& error);
}  // namespace vpe
