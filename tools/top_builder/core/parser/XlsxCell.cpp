#include "parser/XlsxCell.h"
#include <QString>
#include "XlsxCellValue.h"

namespace top {
namespace {
constexpr toolbox::XlsxCellOptions kOpt{15, true, true};
}  // namespace

QString cellText(OpenXLSX::XLWorksheet& sheet, uint32_t row, uint16_t col) {
  return QString::fromStdString(toolbox::xlsxCellStdText(sheet, row, col,
                                                         kOpt));
}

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

}  // namespace top
