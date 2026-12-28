#include "parser/XlsxCellText.h"
#include <cstdint>
#include "XlsxCellValue.h"

namespace apb {
namespace {
constexpr toolbox::XlsxCellOptions kOpt{15, true, true};
}  // namespace

// 셀 하나씩 ws.cell(r,c)로 찾으면 OpenXLSX가 행을 앞에서부터 훑어 O(행²)가
// 되므로, 행 노드가 가진 셀을 왼쪽부터 순서대로 한 번에 읽는다.
QStringList sheetRowTexts(OpenXLSX::XLRow& row, int maxCol) {
  return toolbox::xlsxRowTexts(row, maxCol, kOpt);
}

QString rowTextAt(const QStringList& cells, int column) {
  return toolbox::xlsxRowTextAt(cells, column);
}

uint32_t sheetRowCount(OpenXLSX::XLWorksheet& sheet) {
  return toolbox::xlsxSheetRowCount(sheet);
}

int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap) {
  return toolbox::xlsxSheetLastRow(sheet, cap);
}

}  // namespace apb
