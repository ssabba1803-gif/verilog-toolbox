#include "backend/ApbAppController.h"
#include <QFileInfo>
#include <QTime>
#include "ErrorHint.h"
#include "parser/AddressMapReader.h"

void ApbAppController::openRecent(const QString& pathOrUrl) {
  const QString path = toolbox::RecentFilesStore::localPath(pathOrUrl);
  if (!QFileInfo::exists(path)) {
    recent_.pruneMissing();
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment,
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

void ApbAppController::setAutoReload(bool enabled) {
  autoReload_ = enabled;
  if (enabled) { watcher_.watchFile(excelPath_); }
  else { watcher_.clear(); }
  statusText_ = enabled
      ? QStringLiteral("엑셀이 바뀌면 자동으로 다시 읽습니다.")
      : QStringLiteral("자동 다시 읽기를 껐습니다.");
  pushUi();
}

void ApbAppController::onWatchedFileStable(const QString& path) {
  if (!autoReload_ || path != excelPath_ || path.isEmpty()) { return; }
  reloadFromWatch();
}

void ApbAppController::reloadFromWatch() {
  const QString path = excelPath_;
  if (path.isEmpty()) { return; }
  const QString keepModule = moduleName_;
  QString err;
  apb::MapDocument fresh;
  if (!apb::AddressMapReader::read(path, fresh, err)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile,
        QString("자동 다시 읽기 · %1").arg(fileName_),
        QString("파일이 바뀌었지만 읽지 못했습니다: %1").arg(err),
        "Excel에서 저장이 끝났는지 확인하고, 필요하면 [파일 열기]로 다시 "
        "여세요.");
    pushUi();
    return;
  }
  openFile(path);
  moduleName_ = keepModule;
  reloadNote_ = QString("방금 다시 읽었습니다 · %1 · %2")
                    .arg(fileName_)
                    .arg(QTime::currentTime().toString("HH:mm:ss"));
  statusText_ = reloadNote_;
  pushUi();
}
