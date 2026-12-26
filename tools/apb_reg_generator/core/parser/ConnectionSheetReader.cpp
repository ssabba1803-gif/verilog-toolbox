#include "parser/ConnectionSheetReader.h"
#include "parser/RangeUtil.h"
#include "parser/XlsxCellText.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

bool isBlankConn(const SignalConn& conn) {
  return conn.name.trimmed().isEmpty() && conn.rangeText.trimmed().isEmpty() &&
         conn.directionText.trimmed().isEmpty();
}

// 10000행 상한을 넘는 행 노드가 있으면 조용히 버리지 않고 오류로 남긴다.
void reportRowOverflow(OpenXLSX::XLWorksheet& sheet, MapDocument& doc) {
  const uint32_t rows = sheetRowCount(sheet);
  if (rows <= static_cast<uint32_t>(kSheetReadRowCap)) { return; }
  ValidationError err;
  err.sheet = QStringLiteral("Signal Connection");
  err.cell = cellRef(0, kSheetReadRowCap + 1);
  err.cause = QString("Signal Connection 시트가 %1행 상한을 넘어 %2행까지 "
                      "있습니다.")
                  .arg(kSheetReadRowCap)
                  .arg(rows);
  err.action = "10001행 이후의 내용을 지우고 다시 열어 주세요.";
  doc.errors.append(err);
}

}  // namespace

void ConnectionSheetReader::read(OpenXLSX::XLWorksheet& sheet,
                                 MapDocument& doc) {
  reportRowOverflow(sheet, doc);
  const int lastRow = sheetLastRow(sheet, kSheetReadRowCap);
  for (int r = kFirstDataRow; r <= lastRow; ++r) {
    SignalConn conn;
    conn.excelRow = r;
    conn.name = cellText(sheet, cellRef(0, r));
    conn.rangeText = cellText(sheet, cellRef(1, r));
    conn.directionText = cellText(sheet, cellRef(2, r));
    if (isBlankConn(conn)) { continue; }
    doc.conns.append(conn);
  }
}

}  // namespace apb
