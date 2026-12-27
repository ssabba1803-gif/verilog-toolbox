#include "parser/XlsxInside.h"

#ifdef BP_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <string>
#include <vector>
#include "parser/XlsxCells.h"
#include "parser/XlsxInternal.h"

namespace bypass {
namespace xdetail {
namespace {

constexpr uint32_t kMaxRows = 20000;

QString chooseSheet(const std::vector<std::string>& names) {
  QString exactName;
  QStringList prefNames;
  for (const std::string& n : names) {
    const QString raw = QString::fromStdString(n);
    const QString low = raw.trimmed().toLower();
    if (low == "ports" && exactName.isEmpty()) { exactName = raw; }
    if (low.startsWith("ports_")) { prefNames.append(raw); }
  }
  if (!exactName.isEmpty()) { return exactName; }
  prefNames.sort();
  if (!prefNames.isEmpty()) { return prefNames.first(); }
  if (names.empty()) { return QString(); }
  return QString::fromStdString(names.front());
}

}  // namespace

bool readInside(OpenXLSX::XLDocument& doc, const QString& path,
                const QString& fileName, Design& out,
                QVector<SourceError>& errors) {
  auto wb = doc.workbook();
  const QString sheetName = chooseSheet(wb.worksheetNames());
  if (sheetName.isEmpty()) {
    errors.append(excelErr(fileName, 0, QString(),
        "Excel에 시트가 없습니다.",
        "Port Extractor가 만든 5열 또는 6열(Bypass) .xlsx인지 확인하세요."));
    return false;
  }
  auto ws = wb.worksheet(sheetName.toStdString());
  if (ws.rowCount() > kMaxRows) {
    errors.append(excelErr(fileName, 0, QString(),
        QString("시트 행이 %1행 상한을 넘었습니다.").arg(kMaxRows),
        "Ports 시트는 20,000행 이하만 읽습니다."));
    return false;
  }
  Design design;
  design.sourceFile = path;
  design.fromExcel = true;
  QStringList seen;
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r < 2) { continue; }
    const QStringList cells = rowTexts(row, 6);
    readPortRow(cells, fileName, r, design, seen, errors);
  }
  if (errors.isEmpty() && design.ports.isEmpty()) {
    errors.append(excelErr(fileName, 0, QString(),
        "Ports 시트에 포트가 한 개도 없습니다.",
        "Direction·Bit Depth·Signal Name을 채운 뒤 다시 열어 주세요."));
  }
  if (!errors.isEmpty()) { return false; }
  if (!finalizeDesign(design, fileName, errors)) { return false; }
  design.moduleName = moduleFromStem(path);
  out = design;
  return true;
}

}  // namespace xdetail
}  // namespace bypass
#endif
