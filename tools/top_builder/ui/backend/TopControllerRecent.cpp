#include "backend/TopAppController.h"
#include <QFileInfo>
#include <QTime>
#include "ErrorHint.h"

void TopAppController::openRecent(const QString& pathOrUrl) {
  const QString path = toolbox::RecentFilesStore::localPath(pathOrUrl);
  if (!QFileInfo::exists(path)) {
    recent_.pruneMissing();
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment,
        toolbox::RecentFilesStore::displayName(path),
        "폴더가 이동되었거나 삭제되었습니다(이동/삭제됨).",
        "없는 항목은 최근 목록에서 정리했습니다. 새 위치에서 폴더를 다시 "
        "열어 주세요.");
    statusText_ = "최근 목록에서 없는 폴더를 정리했습니다.";
    pushUi();
    return;
  }
  openFolder(path);
}

void TopAppController::setAutoReload(bool enabled) {
  autoReload_ = enabled;
  if (enabled) { watcher_.watchFile(folderPath_); }
  else { watcher_.clear(); }
  statusText_ = enabled
      ? QStringLiteral("엑셀 폴더가 바뀌면 자동으로 다시 조립합니다.")
      : QStringLiteral("자동 다시 읽기를 껐습니다.");
  pushUi();
}

void TopAppController::onWatchedStable(const QString& path) {
  if (!autoReload_ || path != folderPath_ || path.isEmpty()) { return; }
  rebuild();
  reloadNote_ = QString("방금 다시 읽었습니다 · %1 · %2")
                    .arg(QFileInfo(folderPath_).fileName())
                    .arg(QTime::currentTime().toString("HH:mm:ss"));
  statusText_ = reloadNote_;
  pushUi();
}
