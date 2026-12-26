#include "parser/XlsxCellText.h"

#ifdef APB_HAS_OPENXLSX
#include <cstdint>
#include <OpenXLSX.hpp>
#include <sstream>

namespace apb {
namespace {

QString valueText(OpenXLSX::XLCellValue value) {
  switch (value.type()) {
    case OpenXLSX::XLValueType::Empty:
      return QString();
    case OpenXLSX::XLValueType::String:
      return QString::fromStdString(value.get<std::string>());
    case OpenXLSX::XLValueType::Integer:
      return QString::number(
          static_cast<qlonglong>(value.get<int64_t>()));
    case OpenXLSX::XLValueType::Float: {
      std::ostringstream os;
      os.precision(15);
      os << value.get<double>();
      return QString::fromStdString(os.str());
    }
    case OpenXLSX::XLValueType::Boolean:
      return value.get<bool>() ? QStringLiteral("TRUE")
                               : QStringLiteral("FALSE");
    case OpenXLSX::XLValueType::Error:
      return QStringLiteral("#ERROR");
    default:
      return QString();
  }
}

}  // namespace

// 셀 하나씩 ws.cell(r,c)로 찾으면 OpenXLSX가 행을 앞에서부터 훑어 O(행²)가
// 되므로, 행 노드가 가진 셀을 왼쪽부터 순서대로 한 번에 읽는다.
QStringList sheetRowTexts(OpenXLSX::XLRow& row, int maxCol) {
  QStringList out;
  if (row.cellCount() == 0 || maxCol < 1) { return out; }
  const uint16_t last = static_cast<uint16_t>(maxCol);
  for (auto cell : row.cells(1, last)) {
    const uint16_t col = cell.cellReference().column();
    if (col == 0 || col > last) { continue; }
    while (out.size() < col) { out << QString(); }
    out[col - 1] = valueText(cell.value());
  }
  return out;
}

QString rowTextAt(const QStringList& cells, int column) {
  if (column < 1 || column > cells.size()) { return QString(); }
  return cells.at(column - 1);
}

uint32_t sheetRowCount(OpenXLSX::XLWorksheet& sheet) {
  return sheet.rowCount();
}

int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap) {
  const uint32_t rows = sheetRowCount(sheet);
  if (rows > static_cast<uint32_t>(cap)) { return cap; }
  return static_cast<int>(rows);
}

}  // namespace apb
#else
namespace apb {
QStringList sheetRowTexts(OpenXLSX::XLRow&, int) { return QStringList(); }
QString rowTextAt(const QStringList&, int) { return QString(); }
uint32_t sheetRowCount(OpenXLSX::XLWorksheet&) { return 0; }
int sheetLastRow(OpenXLSX::XLWorksheet&, int) { return 0; }
}  // namespace apb
#endif
