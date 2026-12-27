#include "parser/XlsxRead.h"
#include <QFileInfo>
#include "parser/XlsxInternal.h"
#ifdef MEM_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <exception>
#include <sstream>
#include <string>
#include <vector>

namespace mem {
namespace {

bool isExcelOpenXlsx(const QString& path, const QString& file, Design& out,
                     QVector<SourceError>& errors) {
  OpenXLSX::XLDocument doc;
  doc.open(path.toUtf8().toStdString());
  auto wb = doc.workbook();
  const std::vector<std::string> names = wb.worksheetNames();
  QString cfgSheet;
  QString portsSheet;
  for (const std::string& n : names) {
    const QString qn = QString::fromStdString(n).trimmed();
    const QString low = qn.toLower();
    if (cfgSheet.isEmpty() && low == QLatin1String("memory config")) {
      cfgSheet = qn;
    }
    if (portsSheet.isEmpty() && low == QLatin1String("ports")) {
      portsSheet = qn;
    }
  }
  if (cfgSheet.isEmpty() || portsSheet.isEmpty()) {
    const QString hasCfg = cfgSheet.isEmpty() ? "없음" : "있음";
    const QString hasPorts = portsSheet.isEmpty() ? "없음" : "있음";
    const QString cause = QString(
        "Memory Config 시트와 Ports 시트가 모두 있어야 합니다"
        "(현재 Memory Config: %1, Ports: %2).").arg(hasCfg, hasPorts);
    errors << excelErr(file, 0, QString(), cause,
        "[템플릿 다운로드]로 받은 양식을 사용하세요.");
    doc.close();
    return false;
  }
  const bool cfgOk = xdetail::readConfigSheet(doc, cfgSheet, file, out,
                                              errors);
  const bool portOk = xdetail::readPortsSheet(doc, portsSheet, file, out,
                                              errors);
  doc.close();
  return cfgOk && portOk;
}

}  // namespace
bool readXlsxDesign(const QString& path, Design& out,
                    QVector<SourceError>& errors) {
  out = Design();
  out.fromExcel = true;
  out.sourcePath = path;
  const QString file = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    SourceError e;
    e.file = file;
    e.cause = "파일을 찾을 수 없습니다(이동/삭제됨).";
    e.action = "파일 경로를 확인하고 다시 열어 주세요.";
    e.target = toolbox::ErrorTarget::Environment;
    errors << e;
    return false;
  }
  try {
    return isExcelOpenXlsx(path, file, out, errors);
  } catch (const std::exception& ex) {
    errors << excelErr(file, 0, QString(),
        QString("Excel을 열지 못했습니다: %1")
            .arg(QString::fromUtf8(ex.what())),
        "Excel에서 파일을 다시 저장한 뒤 열어 주세요.");
    return false;
  }
}

}  // namespace mem
#else
namespace mem {
bool readXlsxDesign(const QString&, Design&, QVector<SourceError>& errors) {
  SourceError e;
  e.cause = "OpenXLSX가 반입되지 않아 Excel을 읽을 수 없습니다.";
  e.action = "OpenXLSX가 포함된 빌드를 사용하세요.";
  e.target = toolbox::ErrorTarget::Environment;
  errors << e;
  return false;
}
}  // namespace mem
#endif
