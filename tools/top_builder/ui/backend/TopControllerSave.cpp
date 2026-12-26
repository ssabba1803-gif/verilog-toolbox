#include <QClipboard>
#include <QGuiApplication>
#include <QStringList>
#include "backend/TopAppController.h"
#include "io/SafeSave.h"

void TopAppController::saveVerilog(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = "저장할 .v 파일 경로가 비어 있습니다.";
    pushUi();
    return;
  }
  if (!last_.ok || !topNameError_.isEmpty() || code_.isEmpty()) {
    errorText_ = "먼저 오류 없이 .v 미리보기가 만들어져야 저장할 수 있습니다.";
    pushUi();
    return;
  }
  QString err;
  if (!top::saveTextFileSafely(path, code_, err)) {
    errorText_ = err;
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "Verilog 파일을 저장했습니다: " + path;
  pushUi();
}

void TopAppController::closeErrors() {
  errorDialogOpen_ = false;
  pushUi();
}

void TopAppController::copyErrors() {
  QStringList lines;
  for (const top::SourceError& e : last_.errors) { lines << e.toText(); }
  QGuiApplication::clipboard()->setText(lines.join("\n"));
  statusText_ = QString("오류 %1건을 클립보드에 복사했습니다.")
                    .arg(last_.errors.size());
  pushUi();
}
