#ifdef TOP_HAS_OPENXLSX
#include "parser/WorkbookInternal.h"
#include "parser/RowValidator.h"
#include "parser/XlsxCell.h"

namespace top {
namespace wbdetail {
namespace {

bool rowAllEmpty(const InputRow& row) {
  return row.direction.isEmpty() && row.bitDepth.isEmpty() &&
      row.signal.isEmpty() && row.topNet.isEmpty() && row.topType.isEmpty();
}

}  // namespace

void readOneWorkbookRow(OpenXLSX::XLWorksheet& ws, int r,
                        const QString& fileName, ModuleSource& out,
                        QVector<SourceError>& errors, bool allowBlankTop) {
  InputRow row;
  row.excelRow = r;
  row.direction = cellText(ws, r, 1).trimmed();
  row.bitDepth = cellText(ws, r, 2).trimmed();
  row.signal = cellText(ws, r, 3).trimmed();
  row.topNet = cellText(ws, r, 4).trimmed();
  row.topType = cellText(ws, r, 5).trimmed();
  if (rowAllEmpty(row)) { return; }
  if (allowBlankTop && row.topNet.isEmpty() && row.topType.isEmpty()) {
    const bool ok = validateRowWithoutTop(row, fileName, errors);
    row.valid = ok;
    row.autoFill = ok;
    out.rows.append(row);
    return;
  }
  validateRow(row, fileName, errors);
  out.rows.append(row);
}

}  // namespace wbdetail
}  // namespace top
#endif
