#include "VpeAppController.h"
#include <QFileInfo>
#include <QTime>

void VpeAppController::setAutoReload(bool enabled) {
  autoReload_ = enabled;
  if (enabled) { watcher_.watchFile(inputPath_); }
  else { watcher_.clear(); }
  statusText_ = enabled
      ? QStringLiteral("파일이 바뀌면 자동으로 다시 읽습니다.")
      : QStringLiteral("자동 다시 읽기를 껐습니다.");
  pushUi();
}

void VpeAppController::onWatchedStable(const QString& path) {
  if (!autoReload_ || path != inputPath_ || path.isEmpty()) { return; }
  if (busy_) { pendingReloadNote_ = true; return; }
  pendingReloadNote_ = true;
  startPath(path);
}

void VpeAppController::notifyReloadDone() {
  if (!pendingReloadNote_) { return; }
  pendingReloadNote_ = false;
  reloadNote_ = QString("방금 다시 읽었습니다 · %1 · %2")
                    .arg(QFileInfo(inputPath_).fileName())
                    .arg(QTime::currentTime().toString("HH:mm:ss"));
  pushUi();
}
