#ifdef TOP_HAS_OPENXLSX
#include "parser/WorkbookInternal.h"
#include <QStringList>
#include "parser/SheetPick.h"
#include "parser/XlsxCell.h"

namespace top {
namespace wbdetail {
namespace {
bool isStandardHeader(const QString& h) {
  static const QStringList kStd = {
      QStringLiteral("Direction"), QStringLiteral("Bit Depth"),
      QStringLiteral("Signal Name"), QStringLiteral("Top Net Name"),
      QStringLiteral("Top Type"), QStringLiteral("Connected To"),
      QStringLiteral("점검")};
  return kStd.contains(h);
}

bool isMacroName(const QString& h) {
  if (h.size() < 2) { return false; }
  const QChar first = h.at(0);
  if (first < QLatin1Char('A') || first > QLatin1Char('Z')) { return false; }
  for (int i = 0; i < h.size(); ++i) {
    const QChar c = h.at(i);
    const bool ok = (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
                    (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
                    c == QLatin1Char('_') || c == QLatin1Char('$');
    if (!ok) { return false; }
  }
  return true;
}

bool hasMacro(const WorkbookColumns& cols, const QString& macro) {
  for (const MacroColumn& m : cols.macros) {
    if (m.macro == macro) { return true; }
  }
  return false;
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
                 QVector<SourceError>& errors, WorkbookColumns& cols) {
  const QString d1 = cellText(ws, 1, 4).trimmed();
  const QString e1 = cellText(ws, 1, 5).trimmed();
  if (d1 != "Top Net Name" || e1 != "Top Type") {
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
  cols = WorkbookColumns();
  for (int c = 1; c <= 24; ++c) {
    const QString h = cellText(ws, 1, static_cast<uint16_t>(c)).trimmed();
    if (h == QStringLiteral("점검")) { cols.checkCol = c; continue; }
    if (isStandardHeader(h) || !isMacroName(h)) { continue; }
    MacroColumn m;
    m.macro = h;
    m.col = c;
    cols.macros.append(m);
  }
  // 구 양식(FPGA_RSTN · COND · FPGA_COND)은 USE_FPGA 열로 옮겨 읽는다.
  for (int c = 1; c <= 24; ++c) {
    const QString h = cellText(ws, 1, static_cast<uint16_t>(c)).trimmed();
    if (h == QLatin1String("FPGA_RSTN") && !hasMacro(cols, "USE_FPGA")) {
      MacroColumn m;
      m.macro = QStringLiteral("USE_FPGA");
      m.col = c;
      m.mode = 1;
      cols.macros.append(m);
    }
    if ((h == QLatin1String("COND") || h == QLatin1String("FPGA_COND")) &&
        !hasMacro(cols, "USE_FPGA")) {
      MacroColumn m;
      m.macro = QStringLiteral("USE_FPGA");
      m.col = c;
      m.mode = 2;
      cols.macros.append(m);
    }
  }
  return true;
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
  WorkbookColumns cols;
  if (!checkHeader(ws, file.fileName, errors, cols)) { return false; }
  out.hasCheckColumn = cols.checkCol > 0;
  const uint32_t rows = sheetRowCount(ws);
  if (rows > static_cast<uint32_t>(kPortsReadRowCap)) {
    addFileError(errors, file.fileName,
        QString("Ports 시트가 %1행 상한을 넘어 %2행까지 있습니다.")
            .arg(kPortsReadRowCap).arg(rows),
        "20001행 이후의 빈 행과 내용을 지우고 다시 저장하세요.");
    return false;
  }
  const int lastRow = sheetLastRow(ws, kPortsReadRowCap);
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r < 2) { continue; }
    if (r > lastRow) { break; }
    readOneWorkbookRow(row, r, file.fileName, cols, out, errors);
  }
  readConcatSheet(doc, file.fileName, out, errors);
  return true;
}

}  // namespace wbdetail
}  // namespace top
#else
namespace top {
namespace wbdetail {}
}  // namespace top
#endif
