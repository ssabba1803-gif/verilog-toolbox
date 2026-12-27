#include "parser/WorkbookReader.h"
#include "parser/TopNameRule.h"

#ifndef TOP_HAS_OPENXLSX
namespace top {
bool readModuleWorkbook(const FoundFile& file, ModuleSource& out,
                        QVector<SourceError>& errors, bool allowBlankTop) {
  (void)out;
  (void)allowBlankTop;
  SourceError e;
  e.file = file.fileName;
  e.cause = "OpenXLSX v0.3.2가 반입되지 않아 Excel을 열 수 없습니다.";
  e.action = "third_party/OpenXLSX를 반입한 빌드를 사용하세요.";
  errors.append(e);
  return false;
}
}  // namespace top
#else
#include <QFile>
#include <exception>
#include "io/XlsxPath.h"
#include "parser/WorkbookInternal.h"

namespace top {

bool readModuleWorkbook(const FoundFile& file, ModuleSource& out,
                        QVector<SourceError>& errors, bool allowBlankTop) {
  out = ModuleSource();
  out.index = file.index;
  out.moduleName = file.moduleName;
  out.instanceName = file.instanceName;
  out.fileName = file.fileName;
  out.filePath = file.filePath;
  const QString nameErr = moduleTypeNameError(file.moduleName);
  if (!nameErr.isEmpty()) {
    wbdetail::addFileError(errors, file.fileName, nameErr,
        "파일명을 su<숫자>_<모듈명>.xlsx 형식으로 바꾸세요"
        "(<모듈명>은 영문/숫자/_/$만, 키워드 금지).");
    errors.last().target = toolbox::ErrorTarget::Settings;
    return false;
  }
  QString openPath, tempCopy, err;
  if (!resolveReadablePath(file.filePath, openPath, tempCopy, err)) {
    wbdetail::addFileError(errors, file.fileName, err,
        "파일을 260자 이하 경로로 옮기거나 Excel에서 다시 저장하세요.");
    errors.last().target = toolbox::ErrorTarget::Environment;
    return false;
  }
  bool ok = false;
  try {
    OpenXLSX::XLDocument doc;
    doc.open(openPath.toUtf8().toStdString());
    ok = wbdetail::readOpenDoc(doc, file, out, errors, allowBlankTop);
    doc.close();
  } catch (const std::exception& ex) {
    wbdetail::addFileError(errors, file.fileName,
        QString("Excel 파일을 열지 못했습니다: %1")
            .arg(QString::fromUtf8(ex.what())),
        "Excel에서 열어 다시 저장한 뒤 시도해 주세요.");
  } catch (...) {
    wbdetail::addFileError(errors, file.fileName,
        "Excel 파일을 열지 못했습니다(알 수 없는 오류).",
        "Excel에서 열어 다시 저장한 뒤 시도해 주세요.");
  }
  if (!tempCopy.isEmpty()) { QFile::remove(tempCopy); }
  return ok;
}

}  // namespace top
#endif
