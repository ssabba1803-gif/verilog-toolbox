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

void readOneWorkbookRow(OpenXLSX::XLRow& row, int r, const QString& fileName,
                        ModuleSource& out, QVector<SourceError>& errors,
                        bool allowBlankTop) {
  const QStringList cells = sheetRowTexts(row, 5);
  InputRow input;
  input.excelRow = r;
  input.direction = rowTextAt(cells, 1).trimmed();
  input.bitDepth = rowTextAt(cells, 2).trimmed();
  input.signal = rowTextAt(cells, 3).trimmed();
  input.topNet = rowTextAt(cells, 4).trimmed();
  input.topType = rowTextAt(cells, 5).trimmed();
  if (rowAllEmpty(input)) { return; }
  if (allowBlankTop && input.topNet.isEmpty() && input.topType.isEmpty()) {
    const bool ok = validateRowWithoutTop(input, fileName, errors);
    input.valid = ok;
    input.autoFill = ok;
    out.rows.append(input);
    return;
  }
  validateRow(input, fileName, errors);
  out.rows.append(input);
}

}  // namespace wbdetail
}  // namespace top
#endif
