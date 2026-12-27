#include "parser/TbXlsxParser.h"
#include <QFileInfo>
#include <string>
#include <vector>
#include "ErrorHint.h"

#ifdef TG_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <exception>
#include "parser/TbSehProbe.h"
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

struct XlsxCall { const QString* path; TbDesign* out; QString* error;
  bool ok = false; };

void xlsxThunk(void* p) {
  auto* c = static_cast<XlsxCall*>(p);
  const QString& path = *c->path;
  const QString fileName = QFileInfo(path).fileName();
  try {
    OpenXLSX::XLDocument doc;
    const std::string p8 = path.toUtf8().toStdString();
    doc.open(p8);
    c->ok = readInside(doc, path, fileName, *c->out, *c->error);
    doc.close();
  } catch (const std::exception& ex) {
    *c->error = toolbox::formatError(toolbox::ErrorTarget::ExcelFile,
        fileName,
        QString("Excel을 열지 못했습니다: %1").arg(QString::fromUtf8(ex.what())),
        "Excel에서 파일을 다시 저장한 뒤 열어 주세요.");
    c->ok = false;
  }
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
  XlsxCall c{&path, &out, &error, false};
  if (!tbRunSeh(xlsxThunk, &c, "XLS")) {
    error = "SEH XLS";
    return false;
  }
  return c.ok;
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
