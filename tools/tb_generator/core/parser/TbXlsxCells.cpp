#include "parser/TbXlsxCells.h"
#include "XlsxCellValue.h"

namespace tb {
namespace {
// 기존 TB 표기: Error 셀은 빈 문자열, Boolean은 TRUE/FALSE.
constexpr toolbox::XlsxCellOptions kOpt{15, false, true};
}  // namespace

QStringList tbRowTexts(OpenXLSX::XLRow& row, int maxCol) {
  return toolbox::xlsxRowTexts(row, maxCol, kOpt);
}

QString tbCellAt(const QStringList& cells, int column) {
  return toolbox::xlsxRowTextAt(cells, column);
}

}  // namespace tb
