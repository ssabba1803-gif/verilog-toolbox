#ifdef TOP_HAS_OPENXLSX
#include "parser/WorkbookInternal.h"
#include "parser/XlsxCell.h"

namespace top {
namespace wbdetail {
namespace {
const QString kConcatSheet = QStringLiteral("연접 분해");

bool concatSheetName(OpenXLSX::XLDocument& doc, std::string& out) {
  auto wb = doc.workbook();
  for (const std::string& n : wb.worksheetNames()) {
    if (QString::fromStdString(n) == kConcatSheet) {
      out = n;
      return true;
    }
  }
  return false;
}

bool headerOk(OpenXLSX::XLWorksheet& ws) {
  const char* names[6] = {"Port", "Port Bits", "Top Net", "Net Bits",
                          "비트 출처", "Type"};
  for (uint16_t c = 1; c <= 6; ++c) {
    const QString got = cellText(ws, 1, c).trimmed();
    if (got != QString::fromUtf8(names[c - 1])) { return false; }
  }
  return true;
}

bool rowEmpty(const ConcatRow& r) {
  return r.port.isEmpty() && r.topNet.isEmpty();
}
}  // namespace

void readConcatSheet(OpenXLSX::XLDocument& doc, const QString& fileName,
                     ModuleSource& out, QVector<SourceError>& errors) {
  std::string sheet;
  if (!concatSheetName(doc, sheet)) { return; }
  auto ws = doc.workbook().worksheet(sheet);
  if (!headerOk(ws)) {
    addFileError(errors, fileName,
        "연접 분해 시트 헤더가 올바르지 않습니다.",
        "Port | Port Bits | Top Net | Net Bits | 비트 출처 | Type 헤더를 "
        "유지하세요.");
    errors.last().target = toolbox::ErrorTarget::ExcelFile;
    return;
  }
  const int lastRow = sheetLastRow(ws, kPortsReadRowCap);
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r < 2) { continue; }
    if (r > lastRow) { break; }
    const QStringList cells = sheetRowTexts(row, 6);
    ConcatRow c;
    c.excelRow = r;
    c.port = rowTextAt(cells, 1).trimmed();
    c.portBits = rowTextAt(cells, 2).trimmed();
    c.topNet = rowTextAt(cells, 3).trimmed();
    c.netBits = rowTextAt(cells, 4).trimmed();
    c.bitSource = rowTextAt(cells, 5).trimmed();
    c.type = rowTextAt(cells, 6).trimmed().toLower();
    if (rowEmpty(c)) { continue; }
    out.concatRows.append(c);
  }
}
}  // namespace wbdetail
}  // namespace top
#else
namespace top {
namespace wbdetail {}
}  // namespace top
#endif
