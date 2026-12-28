#include "PreviousInternal.h"
#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <string>
#include <vector>
#include "XlsxCellValue.h"
namespace vpe {
namespace xlsdetail {
// 기존 표기 유지: 부동소수는 ostringstream 기본 정밀도(6), Boolean/Error는 "".
constexpr toolbox::XlsxCellOptions kOpt{0, false, false};
std::string cellText(OpenXLSX::XLWorksheet& ws, uint32_t r, uint16_t c) {
  return toolbox::xlsxCellStdText(ws, r, c, kOpt);
}
// 행 하나를 왼쪽부터 순서대로 훑어 열 번호(1부터) 위치에 담는다.
// 셀 하나씩 ws.cell(r, c)로 찾으면 큰 시트에서 O(행²)가 되어 순회로 읽는다.
std::vector<std::string> sheetRowTexts(OpenXLSX::XLRow& row, uint16_t maxCol) {
  return toolbox::xlsxRowStdTexts(row, maxCol, kOpt);
}
std::string cellTextAt(const std::vector<std::string>& texts, uint16_t col) {
  return toolbox::xlsxStdTextAt(texts, col);
}
}  // namespace xlsdetail
}  // namespace vpe
#endif
