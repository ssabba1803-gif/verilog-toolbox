#include "parser/XlsxInternal.h"
#ifdef MEM_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <sstream>
#include "parser/TextCheck.h"

namespace mem {
namespace xdetail {
namespace {

constexpr uint32_t kMaxRows = 20000;

QString valueText(OpenXLSX::XLCellValue value) {
  switch (value.type()) {
    case OpenXLSX::XLValueType::Empty:
      return QString();
    case OpenXLSX::XLValueType::String:
      return QString::fromStdString(value.get<std::string>());
    case OpenXLSX::XLValueType::Integer:
      return QString::number(static_cast<qlonglong>(value.get<int64_t>()));
    case OpenXLSX::XLValueType::Float: {
      std::ostringstream os;
      os.precision(15);
      os << value.get<double>();
      return QString::fromStdString(os.str());
    }
    case OpenXLSX::XLValueType::Boolean:
      return value.get<bool>() ? QStringLiteral("TRUE")
                               : QStringLiteral("FALSE");
    default:
      return QString();
  }
}

}  // namespace

QStringList rowTexts(OpenXLSX::XLRow& row, int maxCol) {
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

bool allEmpty(const QStringList& cells) {
  for (const QString& c : cells) {
    if (!c.trimmed().isEmpty()) { return false; }
  }
  return true;
}

QString cellAt(const QStringList& cells, int column) {
  if (column < 1 || column > cells.size()) { return QString(); }
  return cells.at(column - 1);
}

bool rowCapOk(OpenXLSX::XLWorksheet& ws, const QString& file,
              QVector<SourceError>& errors) {
  if (ws.rowCount() <= kMaxRows) { return true; }
  errors << excelErr(file, 0, QString(),
      QString("시트 행이 %1행 상한을 넘었습니다.").arg(kMaxRows),
      "필요한 행만 남기고 저장한 뒤 다시 여세요.");
  return false;
}

}  // namespace xdetail
}  // namespace mem
#endif
