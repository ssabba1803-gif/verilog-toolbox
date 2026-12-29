#include "XlsxCellValue.h"
#include <OpenXLSX.hpp>
#include <sstream>

namespace toolbox {
namespace {

std::string valueStdText(const OpenXLSX::XLCellValue& v,
                         const XlsxCellOptions& o) {
  const auto type = v.type();
  if (type == OpenXLSX::XLValueType::Empty) { return std::string(); }
  if (type == OpenXLSX::XLValueType::String) { return v.get<std::string>(); }
  if (type == OpenXLSX::XLValueType::Integer) {
    return std::to_string(v.get<int64_t>());
  }
  if (type == OpenXLSX::XLValueType::Float) {
    std::ostringstream os;
    os.precision(o.floatPrecision > 0 ? o.floatPrecision : 6);
    os << v.get<double>();
    return os.str();
  }
  if (type == OpenXLSX::XLValueType::Boolean && o.boolText) {
    return v.get<bool>() ? "TRUE" : "FALSE";
  }
  if (type == OpenXLSX::XLValueType::Error && o.errorText) {
    return "#ERROR";
  }
  return std::string();
}

}  // namespace

std::string xlsxCellStdText(OpenXLSX::XLWorksheet& sheet, uint32_t row,
                            uint16_t col, const XlsxCellOptions& opt) {
  const auto ref = OpenXLSX::XLCellReference(row, col);
  return valueStdText(sheet.cell(ref).value(), opt);
}

std::vector<std::string> xlsxRowStdTexts(OpenXLSX::XLRow& row,
                                         uint16_t maxCol,
                                         const XlsxCellOptions& opt) {
  std::vector<std::string> out;
  if (row.cellCount() == 0 || maxCol == 0) { return out; }
  const uint16_t last = qMin<uint16_t>(maxCol, 16384);
  out.resize(last);
  for (auto cell : row.cells(1, last)) {
    const uint16_t col = cell.cellReference().column();
    if (col == 0 || col > last) { continue; }
    OpenXLSX::XLCellValue value = cell.value();
    if (value.type() == OpenXLSX::XLValueType::Empty) { continue; }
    out[col - 1] = valueStdText(value, opt);
  }
  return out;
}

std::string xlsxStdTextAt(const std::vector<std::string>& texts,
                          uint16_t col) {
  if (col == 0 || col > texts.size()) { return std::string(); }
  return texts[col - 1];
}

QStringList xlsxRowTexts(OpenXLSX::XLRow& row, int maxCol,
                         const XlsxCellOptions& opt) {
  QStringList out;
  if (row.cellCount() == 0 || maxCol < 1) { return out; }
  // Excel 최대 열(16,384)을 넘지 않게 한다(uint16 캐스팅 오버플로 방지).
  const uint16_t last = static_cast<uint16_t>(qMin(maxCol, 16384));
  for (auto cell : row.cells(1, last)) {
    const uint16_t col = cell.cellReference().column();
    if (col == 0 || col > last) { continue; }
    while (out.size() < col) { out << QString(); }
    out[col - 1] = QString::fromStdString(valueStdText(cell.value(), opt));
  }
  return out;
}

QString xlsxRowTextAt(const QStringList& cells, int column) {
  if (column < 1 || column > cells.size()) { return QString(); }
  return cells.at(column - 1);
}

uint32_t xlsxSheetRowCount(OpenXLSX::XLWorksheet& sheet) {
  return sheet.rowCount();
}

int xlsxSheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap) {
  if (cap <= 0) { return 0; }
  const uint32_t rows = xlsxSheetRowCount(sheet);
  if (rows > static_cast<uint32_t>(cap)) { return cap; }
  return static_cast<int>(rows);
}

}  // namespace toolbox
