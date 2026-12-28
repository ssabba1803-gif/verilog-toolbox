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
                        bool hasCheck, ModuleSource& out,
                        QVector<SourceError>& errors) {
  const QStringList cells = sheetRowTexts(row, 7);
  InputRow input;
  input.excelRow = r;
  input.direction = rowTextAt(cells, 1).trimmed();
  input.bitDepth = rowTextAt(cells, 2).trimmed();
  input.signal = rowTextAt(cells, 3).trimmed();
  input.topNet = rowTextAt(cells, 4).trimmed();
  input.topType = rowTextAt(cells, 5).trimmed();
  if (hasCheck) { input.checkNote = rowTextAt(cells, 7).trimmed(); }
  if (rowAllEmpty(input)) { return; }
  validateRow(input, fileName, errors);
  out.rows.append(input);
}

}  // namespace wbdetail
}  // namespace top
#endif
