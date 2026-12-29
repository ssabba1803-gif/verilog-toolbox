#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include <QUrl>
#include "ErrorHint.h"
#include "SettingsStore.h"
#include "pipeline/FolderScan.h"

namespace {
void addHeaderDir(QStringList& dirs, const QString& path) {
  const QString d = QFileInfo(path).absolutePath();
  if (!dirs.contains(d)) { dirs.append(d); }
}
}  // namespace

void VpeFolderController::openFolder(const QString& pathOrUrl) {
  if (busy_) { return; }
  QString path = pathOrUrl;
  if (path.startsWith("file://")) { path = QUrl(path).toLocalFile(); }
  clearState();
  folder_ = path;
  folderName_ = QFileInfo(path).fileName();
  if (folderName_.isEmpty()) { folderName_ = path; }
  applyScan(path);
  applyTopPlan(QString());
  if (settings_ != nullptr) {
    settings_->setLastDir(QFileInfo(path).absolutePath());
  }
  pushUi();
}

void VpeFolderController::applyScan(const QString& folder) {
  vpe::FolderScan scan = vpe::scanVerilogFolder(folder.toStdString());
  if (!scan.ok) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, folderName_,
        QString::fromStdString(scan.error),
        "폴더 경로와 읽기 권한을 확인하세요.");
    return;
  }
  items_.clear();
  headerDirs_.clear();
  for (const vpe::FolderEntry& e : scan.entries) {
    Item it;
    it.path = QString::fromStdString(e.path);
    it.relPath = QString::fromStdString(e.relPath);
    it.name = QString::fromStdString(e.name);
    it.ext = QString::fromStdString(e.ext);
    it.reason = QString::fromStdString(e.reason);
    it.recognized = e.recognized;
    it.checked = e.recognized;  // 인식된 .v/.sv는 기본 선택
    items_.append(it);
    if (e.ext == ".vh" || e.ext == ".svh" || e.ext == ".inc") {
      addHeaderDir(headerDirs_, it.path);
    }
  }
  // 기본 출력 폴더 = 마지막으로 저장한 폴더(있으면), 없으면 선택한 폴더.
  const QString lastDir = settings_ != nullptr ? settings_->outputDir()
                                               : QString();
  outputDir_ = (!lastDir.isEmpty() && QFileInfo(lastDir).isDir())
                   ? lastDir : folder;
}
