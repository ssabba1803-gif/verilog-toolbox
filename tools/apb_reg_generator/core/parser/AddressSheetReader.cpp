#ifdef APB_HAS_OPENXLSX
#include "parser/AddressSheetReader.h"
#include <OpenXLSX.hpp>
#include "parser/RangeUtil.h"
#include "parser/XlsxCellText.h"
#include "types/AddressConstants.h"
namespace apb {
namespace {
constexpr int kAddressMaxCol = 7;  // A~G열. D열(Signal)은 읽지 않는다.
constexpr int kLastAddressRow = kFirstDataRow + kAddressRowCount - 1;

bool anyContent(const QStringList& cells) {
  for (int col : {1, 2, 3, 5, 6, 7}) {
    if (!rowTextAt(cells, col).trimmed().isEmpty()) { return true; }
  }
  return false;
}
void fillTemplateRow(const QStringList& cells, AddressRow& row) {
  row.addressText = rowTextAt(cells, 1);
  row.bitSignal = rowTextAt(cells, 2).trimmed();
  row.initialText = rowTextAt(cells, 3).trimmed();
  row.readOnlyText = rowTextAt(cells, 5).trimmed();
  row.accessText = rowTextAt(cells, 6).trimmed();
  row.resetText = rowTextAt(cells, 7).trimmed();
  row.used = !row.bitSignal.isEmpty();
}

void checkExtraRow(const QStringList& cells, int r, MapDocument& doc) {
  if (!anyContent(cells)) { return; }
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cellRef(1, r);
  err.cause = QString("512행을 초과하는 %1행에 내용이 있습니다").arg(r);
  err.action = "Address Map은 2~513행(주소 0~511)만 사용합니다.";
  doc.errors.append(err);
}

void appendOverflowError(uint32_t rows, MapDocument& doc) {
  ValidationError err;
  err.sheet = QStringLiteral("Address Map");
  err.cell = cellRef(0, kSheetReadRowCap + 1);
  err.cause = QString("Address Map 시트가 %1행 상한을 넘어 %2행까지 "
                      "있습니다(유효 범위는 2~513행).")
                  .arg(kSheetReadRowCap)
                  .arg(rows);
  err.action = "Address Map은 2~513행(주소 0~511)만 사용합니다. "
               "514행 이후 내용과 서식을 지우고 다시 열어 주세요.";
  doc.errors.append(err);
}

// 행 노드를 순서대로 훑어 2~513행을 채우고 514행 이후 내용은 오류로 모은다.
void scanRows(OpenXLSX::XLWorksheet& sheet, MapDocument& doc, int last) {
  for (auto& row : sheet.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r > last) { break; }
    if (r < kFirstDataRow) { continue; }
    if (r <= kLastAddressRow) {
      const QStringList cells = sheetRowTexts(row, kAddressMaxCol);
      fillTemplateRow(cells, doc.rows[r - kFirstDataRow]);
      continue;
    }
    checkExtraRow(sheetRowTexts(row, kAddressMaxCol), r, doc);
  }
}

}  // namespace

void AddressSheetReader::read(OpenXLSX::XLWorksheet& sheet, MapDocument& doc) {
  const uint32_t rows = sheetRowCount(sheet);
  const bool overflow = rows > static_cast<uint32_t>(kSheetReadRowCap);
  for (int a = 0; a < kAddressCount; ++a) {
    AddressRow row;
    row.excelRow = a + kFirstDataRow;
    doc.rows.append(row);
  }
  // 상한 초과 시에는 시트 끝까지 훑지 않고 템플릿 행(2~513)만 읽는다.
  const int last = overflow ? kLastAddressRow
                            : sheetLastRow(sheet, kSheetReadRowCap);
  scanRows(sheet, doc, last);
  if (overflow) { appendOverflowError(rows, doc); }
}

}  // namespace apb
#else
#include "parser/AddressSheetReader.h"
namespace apb {
void AddressSheetReader::read(OpenXLSX::XLWorksheet&, MapDocument&) {}
}  // namespace apb
#endif
