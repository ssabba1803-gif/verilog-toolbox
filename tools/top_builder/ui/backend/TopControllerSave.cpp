#include <QClipboard>
#include <QFileInfo>
#include <QGuiApplication>
#include <QStringList>
#include "backend/TopAppController.h"
#include "ErrorHint.h"
#include "io/SafeSave.h"

void TopAppController::saveVerilog(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "Top Verilog 저장",
        "저장할 .v 파일 경로가 비어 있습니다.", "저장 위치를 지정하세요.");
    setNotice("error", "저장 실패 — 저장할 .v 파일 경로가 비어 있습니다");
    pushUi();
    return;
  }
  if (!last_.ok || !topNameError_.isEmpty() || code_.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "Top Verilog 저장",
        "오류 없이 .v 미리보기가 만들어져야 저장할 수 있습니다.",
        "오류를 고친 뒤 [▶ 실행]을 누르세요.");
    setNotice("error", "저장 실패 — 오류 없이 .v가 만들어져야 저장할 수 "
                       "있습니다");
    pushUi();
    return;
  }
  QString err;
  if (!top::saveTextFileSafely(path, code_, err)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    setNotice("error", "저장 실패 — " + err);
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "저장 완료 · " + path;
  setNotice("ok", statusText_);
  pushUi();
}

void TopAppController::openErrors() {
  errorDialogOpen_ = !last_.errors.isEmpty();
  if (!errorDialogOpen_) { statusText_ = "표시할 오류가 없습니다."; }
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
