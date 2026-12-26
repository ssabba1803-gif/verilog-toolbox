#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#include "../types/PreviousPort.h"
#include "PreviousReader.h"

#ifdef VPE_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace vpe {
namespace xlsdetail {
struct DetailRow {
  std::string moduleName;
  std::string name;
  std::string comment;
};
struct DetailIndex {
  std::unordered_map<std::string, std::vector<size_t>> byName;
};

// 상한 초과를 공통 형식의 오류 문구로 만든다.
inline std::string rowCapError(const std::string& sheet, uint32_t rows) {
  return "이전 Excel " + sheet + " 시트가 " +
      std::to_string(kPreviousReadRowCap) + "행 상한을 넘어 " +
      std::to_string(rows) + "행까지 있습니다";
}
std::string cellText(OpenXLSX::XLWorksheet& ws, uint32_t r, uint16_t c);
std::vector<std::string> sheetRowTexts(OpenXLSX::XLRow& row,
                                       uint16_t maxCol);
std::string cellTextAt(const std::vector<std::string>& texts, uint16_t col);
void readDetails(OpenXLSX::XLDocument& doc, std::vector<DetailRow>& out,
                 std::string& error);
DetailIndex indexDetails(const std::vector<DetailRow>& rows);
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const DetailIndex& index,
                      const std::string& sheet, const std::string& name);
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const std::string& sheet, const std::string& name);
std::string commentFor(const std::vector<DetailRow>& rows,
                       const std::string& module, const std::string& name);
std::string commentFor(const std::vector<DetailRow>& rows,
                       const DetailIndex& index,
                       const std::string& module, const std::string& name);
}  // namespace xlsdetail
}  // namespace vpe
#endif
