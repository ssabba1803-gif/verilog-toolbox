#include "PreviousInternal.h"
#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <sstream>
#include <string>
#include <vector>
namespace vpe {
namespace xlsdetail {
std::string cellText(OpenXLSX::XLWorksheet& ws, uint32_t r, uint16_t c) {
  auto cell = ws.cell(OpenXLSX::XLCellReference(r, c));
  auto type = cell.value().type();
  if (type == OpenXLSX::XLValueType::Empty) { return ""; }
  if (type == OpenXLSX::XLValueType::String) {
    return cell.value().get<std::string>();
  }
  if (type == OpenXLSX::XLValueType::Integer) {
    return std::to_string(cell.value().get<int64_t>());
  }
  if (type == OpenXLSX::XLValueType::Float) {
    std::ostringstream ss;
    ss << cell.value().get<double>();
    return ss.str();
  }
  return "";
}
// 행 하나를 왼쪽부터 순서대로 훑어 열 번호(1부터) 위치에 담는다.
// 셀 하나씩 ws.cell(r,c)로 찾으면 큰 시트에서 O(행²)가 되어 순회로 읽는다.
std::vector<std::string> sheetRowTexts(OpenXLSX::XLRow& row, uint16_t maxCol) {
  std::vector<std::string> out;
  if (row.cellCount() == 0 || maxCol == 0) { return out; }
  out.resize(maxCol);
  for (auto cell : row.cells(1, maxCol)) {
    const uint16_t col = cell.cellReference().column();
    if (col == 0 || col > maxCol) { continue; }
    auto type = cell.value().type();
    if (type == OpenXLSX::XLValueType::Empty) { continue; }
    if (type == OpenXLSX::XLValueType::String) {
      out[col - 1] = cell.value().get<std::string>();
    } else if (type == OpenXLSX::XLValueType::Integer) {
      out[col - 1] = std::to_string(cell.value().get<int64_t>());
    } else if (type == OpenXLSX::XLValueType::Float) {
      std::ostringstream ss;
      ss << cell.value().get<double>();
      out[col - 1] = ss.str();
    }
  }
  return out;
}
std::string cellTextAt(const std::vector<std::string>& texts, uint16_t col) {
  if (col == 0 || col > texts.size()) { return ""; }
  return texts[col - 1];
}
}  // namespace xlsdetail
}  // namespace vpe
#endif
