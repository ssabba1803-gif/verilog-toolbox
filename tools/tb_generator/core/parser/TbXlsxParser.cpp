#include "parser/TbXlsxParser.h"
#include <QFileInfo>
#include <cstdio>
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
  fprintf(stderr, "TBDBG XLS3 [%s]\n", sheetName.toUtf8().constData());
  if (sheetName.isEmpty()) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile, fileName,
        "Excel에 시트가 없습니다.",
        "Port Extractor로 저장한 5열 Ports .xlsx인지 확인하세요.");
    return false;
  }
  auto ws = wb.worksheet(sheetName.toStdString());
  out = TbDesign();
  out.sourceFile = path;
  out.fromExcel = true;
  out.moduleName = moduleFromStem(path);
  fprintf(stderr, "TBDBG XLS4\n");
  const bool ok = readPorts(ws, fileName, out, error);
  fprintf(stderr, "TBDBG XLS5 ok=%d\n", ok ? 1 : 0);
  return ok;
}

}  // namespace

bool parseXlsxFile(const QString& path, TbDesign& out, QString& error) {
  const QString fileName = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::Environment, fileName,
        "파일을 찾을 수 없습니다(이동/삭제됨).",
        "파일 경로를 확인하고 다시 열어 주세요.");
    return false;
  }
  fprintf(stderr, "TBDBG XLS1\n");
  try {
    OpenXLSX::XLDocument doc;
    fprintf(stderr, "TBDBG XLS1a\n");
    const std::string p8 = path.toUtf8().toStdString();
    fprintf(stderr, "TBDBG XLS1b [%s]\n", p8.c_str());
    doc.open(p8);
    fprintf(stderr, "TBDBG XLS2\n");
    const bool ok = readInside(doc, path, fileName, out, error);
    doc.close();
    return ok;
  } catch (const std::exception& ex) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile, fileName,
        QString("Excel을 열지 못했습니다: %1").arg(QString::fromUtf8(ex.what())),
        "Excel에서 파일을 다시 저장한 뒤 열어 주세요.");
    return false;
  }
}

}  // namespace tb
#else
namespace tb {
bool parseXlsxFile(const QString&, TbDesign&, QString& error) {
  error = "OpenXLSX가 반입되지 않아 Excel을 읽을 수 없습니다.";
  return false;
}
}  // namespace tb
#endif
