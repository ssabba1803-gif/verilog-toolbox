#include "backend/MemAppController.h"
#include <QFileInfo>
#include <QTime>
#include "ErrorHint.h"
#include "api/MemBuilder.h"

void MemAppController::loadFile(const QString& path) {
  inputPath_ = path;
  fileName_ = QFileInfo(path).fileName();
  hasFile_ = true;
  recent_.add(path);
  reloadNote_.clear();
  savedPath_.clear();
  if (autoReload_) { watcher_.watchFile(path); }
  else { watcher_.clear(); }
  mem::MemResult res;
  const bool ok = mem::buildFromExcel(path, res);
  applyResult(res);
  if (ok) {
    statusText_ = QString("메모리 래퍼를 만들었습니다: %1, %2 — "
                          "[④ 래퍼 + TCL + 초기값 저장]을 누르세요.")
                      .arg(res.outputName, res.tclName);
  } else {
    statusText_ = QString("오류 %1건 — Excel을 수정한 뒤 다시 열어 주세요.")
                      .arg(res.errors.size());
  }
}

void MemAppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    failSettings("파일 열기", "열 파일 경로가 비어 있습니다.",
                 "[Excel(.xlsx) 열기]로 파일을 고르세요.");
    return;
  }
  if (QFileInfo(path).suffix().toLower() != QLatin1String("xlsx")) {
    last_ = mem::MemResult();
    codeReady_ = false;
    hasFile_ = false;
    fileName_ = QFileInfo(path).fileName();
    suggestedUrl_.clear();
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        fileName_, "Excel(.xlsx) 파일만 지원합니다.",
        "[템플릿 다운로드]로 받은 .xlsx 양식이나 Memory Config·Ports 시트가 "
        "든 .xlsx를 여세요.");
    statusText_ = "파일을 읽지 못했습니다. 아래 오류 안내를 확인하세요.";
    pushUi();
    return;
  }
  loadFile(path);
  pushUi();
}

void MemAppController::openRecent(const QString& pathOrUrl) {
  const QString path = toolbox::RecentFilesStore::localPath(pathOrUrl);
  if (!QFileInfo::exists(path)) {
    recent_.pruneMissing();
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        toolbox::RecentFilesStore::displayName(path),
        "파일이 이동되었거나 삭제되었습니다(이동/삭제됨).",
        "없는 항목은 최근 목록에서 정리했습니다. 새 위치에서 파일을 다시 "
        "열어 주세요.");
    statusText_ = "최근 목록에서 없는 파일을 정리했습니다.";
    pushUi();
    return;
  }
  openFile(path);
}

void MemAppController::setAutoReload(bool enabled) {
  autoReload_ = enabled;
  if (enabled) { watcher_.watchFile(inputPath_); }
  else { watcher_.clear(); }
  statusText_ = enabled
      ? QStringLiteral("엑셀이 바뀌면 자동으로 다시 읽습니다.")
      : QStringLiteral("자동 다시 읽기를 껐습니다.");
  pushUi();
}

void MemAppController::onWatchedFileStable(const QString& path) {
  if (!autoReload_ || path != inputPath_ || path.isEmpty()) { return; }
  loadFile(path);
  if (!codeReady_) { return; }
  reloadNote_ = QString("방금 다시 읽었습니다 · %1 · %2")
                    .arg(fileName_)
                    .arg(QTime::currentTime().toString("HH:mm:ss"));
  statusText_ = reloadNote_;
  pushUi();
}
