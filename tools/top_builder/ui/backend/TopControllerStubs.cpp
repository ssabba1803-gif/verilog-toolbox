#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QMap>
#include "ErrorHint.h"
#include "generator/SubmoduleStub.h"
#include "io/SafeSave.h"

void TopAppController::saveStubs(const QString& folderUrl) {
  const QString dir = normalizePath(folderUrl);
  if (dir.isEmpty() || !last_.errors.isEmpty() || last_.modules.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "서브모듈 스텁 저장",
        "오류 없이 조립된 뒤에만 스텁 .v를 저장할 수 있습니다.",
        "오류를 고친 뒤 [▶ 실행]을 누르세요.");
    setNotice("error", "저장 실패 — 오류 없이 조립된 뒤에만 스텁 .v를 "
                       "저장할 수 있습니다");
    pushUi();
    return;
  }
  const QMap<QString, QString> files =
      top::buildSubmoduleStubs(last_.modules, last_.params);
  int saved = 0;
  for (auto it = files.constBegin(); it != files.constEnd(); ++it) {
    QString err;
    const QString path = QDir(dir).filePath(it.key());
    if (!top::saveTextFileSafely(path, it.value(), err)) {
      errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
          QFileInfo(path).fileName(), err,
          "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
      setNotice("error", "저장 실패 — " + err);
      pushUi();
      return;
    }
    ++saved;
  }
  errorText_.clear();
  statusText_ = QString("저장 완료 · %1 (스텁 %2개)").arg(dir).arg(saved);
  setNotice("ok", statusText_);
  pushUi();
}
