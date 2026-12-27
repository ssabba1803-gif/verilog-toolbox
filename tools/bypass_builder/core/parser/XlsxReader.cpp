#include "parser/XlsxReader.h"
#include <QFileInfo>
#include "parser/XlsxInternal.h"
#ifdef BP_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <exception>
#include "parser/XlsxInside.h"

namespace bypass {

bool parseXlsxFile(const QString& path, Design& out,
                   QVector<SourceError>& errors) {
  const QString fileName = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    SourceError e;
    e.file = fileName;
    e.cause = "파일을 찾을 수 없습니다(이동/삭제됨).";
    e.action = "파일 경로를 확인하고 다시 열어 주세요.";
    e.target = toolbox::ErrorTarget::Environment;
    errors.append(e);
    return false;
  }
  try {
    OpenXLSX::XLDocument doc;
    doc.open(path.toUtf8().toStdString());
    const bool ok = xdetail::readInside(doc, path, fileName, out, errors);
    doc.close();
    return ok;
  } catch (const std::exception&) {
    errors.append(xdetail::excelErr(fileName, 0, QString(),
        "Excel 파일을 열지 못했습니다. 깨졌거나 Excel 형식이 아닐 수 있습니다.",
        "Excel에서 파일을 다시 저장한 뒤 열어 주세요."));
    return false;
  }
}

}  // namespace bypass
#else
namespace bypass {
bool parseXlsxFile(const QString&, Design&, QVector<SourceError>& errors) {
  SourceError e;
  e.cause = "Excel을 읽는 기능이 포함되지 않은 빌드입니다.";
  e.action = "정식 배포본으로 다시 설치하세요.";
  e.target = toolbox::ErrorTarget::Environment;
  errors.append(e);
  return false;
}
}  // namespace bypass
#endif
