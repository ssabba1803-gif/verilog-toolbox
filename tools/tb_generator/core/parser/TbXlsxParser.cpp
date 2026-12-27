#include "parser/TbXlsxParser.h"
#include <QFileInfo>
#include <string>
#include <vector>
#include "ErrorHint.h"

#ifdef TG_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <exception>
#include "parser/TbXlsxInternal.h"

namespace tb {
namespace {
QString chooseSheet(const std::vector<std::string>& names) {
  for (const std::string& n : names) {
    const QString qn = QString::fromStdString(n);
    if (qn == "Ports" || qn.startsWith("Ports_")) { return qn; }
  }
  if (names.empty()) { return QString(); }
  return QString::fromStdString(names.front());
}

bool readInside(OpenXLSX::XLDocument& doc, const QString& path,
                const QString& fileName, TbDesign& out, QString& error) {
  auto wb = doc.workbook();
  const QString sheetName = chooseSheet(wb.worksheetNames());
  if (sheetName.isEmpty()) {
    error = toolbox::formatError(toolbox::ErrorTarget::ExcelFile, fileName,
        "Excel에 시트가 없습니다.",
        "Port Extractor로 저장한 5열 Ports .xlsx인지 확인하세요.");
    return false;
  }
  auto ws = wb.worksheet(sheetName.toStdString());
  out = TbDesign();
  out.sourceFile = path;
  out.fromExcel = true;
  out.moduleName = moduleFromStem(path);
  return readPorts(ws, fileName, out, error);
}
}  // namespace

bool parseXlsxFile(const QString& path, TbDesign& out, QString& error) {
  const QString fileName = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    error = toolbox::formatError(toolbox::ErrorTarget::Environment, fileName,
        "파일을 찾을 수 없습니다(이동/삭제됨).",
        "파일 경로를 확인하고 다시 열어 주세요.");
    return false;
  }
  try {
    OpenXLSX::XLDocument doc;
    const std::string p8 = path.toUtf8().toStdString();
    doc.open(p8);
    const bool ok = readInside(doc, path, fileName, out, error);
    doc.close();
    return ok;
  } catch (const std::exception&) {
    error = toolbox::formatError(toolbox::ErrorTarget::ExcelFile, fileName,
        "Excel 파일을 열지 못했습니다. 깨졌거나 Excel 형식이 아닐 수 있습니다.",
        "Excel에서 파일을 다시 저장한 뒤 열어 주세요.");
    return false;
  }
}

}  // namespace tb
#else
namespace tb {
bool parseXlsxFile(const QString&, TbDesign&, QString& error) {
  error = toolbox::formatError(toolbox::ErrorTarget::Environment, "Excel 열기",
      "Excel을 읽는 기능이 포함되지 않은 빌드입니다.",
      "정식 배포본으로 다시 설치하세요.");
  return false;
}
}  // namespace tb
#endif
