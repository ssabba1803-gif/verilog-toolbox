#ifdef TOP_HAS_OPENXLSX
#include "parser/WorkbookInternal.h"
#include "parser/RowValidator.h"
#include "parser/SheetPick.h"
#include "parser/XlsxCell.h"

namespace top {
namespace wbdetail {
namespace {

bool rowAllEmpty(const InputRow& row) {
  return row.direction.isEmpty() && row.bitDepth.isEmpty() &&
      row.signal.isEmpty() && row.topNet.isEmpty() && row.topType.isEmpty();
}

void readOneRow(OpenXLSX::XLWorksheet& ws, int r, const QString& fileName,
                ModuleSource& out, QVector<SourceError>& errors) {
  InputRow row;
  row.excelRow = r;
  row.direction = cellText(ws, r, 1).trimmed();
  row.bitDepth = cellText(ws, r, 2).trimmed();
  row.signal = cellText(ws, r, 3).trimmed();
  row.topNet = cellText(ws, r, 4).trimmed();
  row.topType = cellText(ws, r, 5).trimmed();
  if (rowAllEmpty(row)) { return; }
  validateRow(row, fileName, errors);
  out.rows.append(row);
}

}  // namespace

void addFileError(QVector<SourceError>& errors, const QString& fileName,
                  const QString& cause, const QString& action) {
  SourceError e;
  e.file = fileName;
  e.cause = cause;
  e.action = action;
  errors.append(e);
}

bool checkHeader(OpenXLSX::XLWorksheet& ws, const QString& fileName,
                 QVector<SourceError>& errors) {
  const QString d1 = cellText(ws, 1, 4).trimmed();
  const QString e1 = cellText(ws, 1, 5).trimmed();
  if (d1 == "Top Net Name" && e1 == "Top Type") { return true; }
  SourceError e;
  e.file = fileName;
  e.row = 1;
  e.column = "D";
  e.cause = "Top Net Name / Top Type 열이 없습니다(3열 양식).";
  e.action = "Port Extractor에서 [Excel 저장]을 다시 실행해 5열 양식을 만든 뒤 "
      "Top Net Name · Top Type 열을 채우세요.";
  errors.append(e);
  return false;
}

bool readOpenDoc(OpenXLSX::XLDocument& doc, const FoundFile& file,
                 ModuleSource& out, QVector<SourceError>& errors) {
  auto wb = doc.workbook();
  QStringList names;
  for (const std::string& n : wb.worksheetNames()) {
    names.append(QString::fromStdString(n));
  }
  const QString sheetName = pickPortsSheet(names);
  if (sheetName.isEmpty()) {
    addFileError(errors, file.fileName, "Ports 시트를 찾을 수 없습니다.",
                 "Port Extractor가 만든 .xlsx(Ports 시트 포함)를 쓰세요.");
    return false;
  }
  auto ws = wb.worksheet(sheetName.toUtf8().toStdString());
  if (!checkHeader(ws, file.fileName, errors)) { return false; }
  const int lastRow = sheetLastRow(ws, 20000);
  for (int r = 2; r <= lastRow; ++r) {
    readOneRow(ws, r, file.fileName, out, errors);
  }
  return true;
}

}  // namespace wbdetail
}  // namespace top
#else
namespace top {
namespace wbdetail {}
}  // namespace top
#endif
