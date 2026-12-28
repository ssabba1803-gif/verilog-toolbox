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

// 검증용: 지정 시트에서 rowNumber 행의 1..cellCount 열 값을 읽는다.
bool readSheetRowN(const std::string& path, const std::string& sheetName,
                   unsigned int rowNumber, unsigned int cellCount,
                   std::vector<std::string>& out, std::string& error);

// 검증용: .xlsx 안에 지정 이름의 시트가 있는지 확인한다.
bool excelSheetExists(const std::string& path, const std::string& sheetName,
                      bool& exists, std::string& error);
}  // namespace vpe
