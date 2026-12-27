#include "backend/MemAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>
#include "ErrorHint.h"
#include "api/MemBuilder.h"

bool MemAppController::writeText(const QString& path, const QString& text) {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  const QByteArray data = text.toUtf8();
  if (f.write(data) != data.size()) { return false; }
  return f.commit();
}

void MemAppController::saveAll(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    failSettings("저장", "저장할 위치가 비어 있습니다.",
                 "저장 위치를 지정하세요.");
    return;
  }
  if (!codeReady_) {
    failSettings("저장", "아직 저장할 래퍼가 없습니다.",
                 "먼저 Excel(.xlsx) 파일을 열어 미리보기를 만드세요.");
    return;
  }
  const QString dir = QFileInfo(path).absolutePath();
  const QString mod = last_.moduleName;
  QStringList saved;
  QStringList names{mod + ".v", last_.tclName};
  QStringList texts{last_.verilog, last_.tcl};
  if (last_.hasInit) {
    names << last_.hexName << last_.coeName;
    texts << last_.hexText << last_.coeText;
  }
  for (int i = 0; i < names.size(); ++i) {
    const QString p = QDir(dir).filePath(names.at(i));
    if (!writeText(p, texts.at(i))) {
      savedPath_.clear();
      errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
          names.at(i),
          "파일을 저장할 수 없습니다: " + QDir::toNativeSeparators(p),
          "폴더 권한과 파일이 다른 프로그램에서 열려 있지 않은지 확인하세요.");
      pushUi();
      return;
    }
    saved << names.at(i);
  }
  savedPath_ = QDir(dir).filePath(mod + ".v");
  errorText_.clear();
  statusText_ = "저장했습니다: " + QDir::toNativeSeparators(dir) + " (" +
                saved.join(", ") + ")";
  pushUi();
}

void MemAppController::saveTemplate(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    failSettings("템플릿 다운로드", "저장할 템플릿 경로가 비어 있습니다.",
                 "저장 위치를 지정하세요.");
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += ".xlsx"; }
  QString err;
  if (!mem::writeTemplate(path, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "5종 예시가 든 템플릿을 저장했습니다: " + path;
  pushUi();
}
