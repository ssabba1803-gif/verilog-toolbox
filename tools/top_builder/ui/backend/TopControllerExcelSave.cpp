#include "backend/TopAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "backend/TopExcelSaveUtil.h"
#include "builder/TopBuilder.h"

void TopAppController::saveEditedExcel() {
  saveEditsFor(QString(), false);
}

void TopAppController::saveEditedExcelAs(const QString& pathOrUrl) {
  saveEditsFor(pathOrUrl, true);
}

bool TopAppController::saveEditsFor(const QString& target, bool asCopy) {
  if (!hasFolder_ || rowEdits_.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "수정 Excel 저장", "저장할 수정 내용이 없습니다.",
        "연결 점검 패널에서 Top Net Name / Top Type을 먼저 고치세요.");
    setNotice("error", "저장 실패 — 저장할 수정 내용이 없습니다");
    pushUi();
    return false;
  }
  const QString spec = normalizePath(target).trimmed();
  if (asCopy && spec.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "다른 이름으로 저장", "저장할 이름이나 폴더가 비어 있습니다.",
        "저장할 파일 이름 또는 폴더를 다시 고르세요.");
    setNotice("error", "저장 실패 — 저장할 이름이나 폴더가 비어 있습니다");
    pushUi();
    return false;
  }
  const int fileCount = static_cast<int>(rowEdits_.size());
  const bool multi = fileCount > 1;
  if (asCopy && multi &&
      QFileInfo(spec).suffix().toLower() == QLatin1String("xlsx")) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "다른 이름으로 저장", "수정된 파일이 여러 개라 한 파일 이름으로는 "
        "저장할 수 없습니다.",
        "폴더를 고르면 그 폴더에 수정된 파일을 같은 이름으로 저장합니다.");
    setNotice("error", "저장 실패 — 수정된 파일이 여러 개라 한 파일 이름으로는 "
                       "저장할 수 없습니다");
    pushUi();
    return false;
  }
  if (asCopy && multi && !QFileInfo(spec).isDir()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(spec).fileName(), "저장할 폴더를 찾을 수 없습니다.",
        "있어야 할 폴더를 다시 고르세요.");
    setNotice("error", "저장 실패 — 저장할 폴더를 찾을 수 없습니다");
    pushUi();
    return false;
  }
  topsave::SaveSummary sum;
  const QString firstErr = topsave::saveAllEdits(
      last_, folderPath_, rowEdits_, spec, asCopy, sum);
  errorText_ = firstErr;
  const int remaining = topsave::countEditedRows(rowEdits_);
  applyBuild(top::buildFromFolder(folderPath_, topName_, instOpts_,
                                  rowEdits_));
  const QString saved = topsave::buildSaveStatus(sum, asCopy, remaining);
  statusText_ = saved.isEmpty() ? QString() : "저장 완료 · " + saved;
  if (firstErr.isEmpty() && sum.files > 0) {
    setNotice("ok", "저장 완료 · " + (asCopy ? spec : folderPath_));
  } else {
    setNotice("error", "저장 실패 — 수정 Excel을 저장하지 못했습니다");
  }
  pushUi();
  return firstErr.isEmpty();
}
