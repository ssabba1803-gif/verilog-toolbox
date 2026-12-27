#include "WorkspaceController.h"
#include <QFileInfo>
#include <QSaveFile>
#include <QUrl>
#include "backend/ApbAppController.h"
#include "backend/TopAppController.h"
#include "backend/VpeAppController.h"

WorkspaceController::WorkspaceController(VpeAppController* vpe,
                                         ApbAppController* apb,
                                         TopAppController* top,
                                         QObject* parent)
    : QObject(parent), vpe_(vpe), apb_(apb), top_(top) {
  pushUi();
}

QString WorkspaceController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void WorkspaceController::setStatus(const QString& text, bool isError) {
  statusText_ = text;
  statusError_ = isError;
  pushUi();
}

void WorkspaceController::pushUi() {
  QVariantMap map;
  map.insert("workspaceStatus", statusText_);
  map.insert("workspaceError", statusError_);
  ui_ = map;
  emit uiChanged();
}

void WorkspaceController::saveWorkspace(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    setStatus("저장할 작업 파일 경로가 비어 있습니다.", true);
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += ".json"; }
  toolbox::WorkspaceState state;
  if (top_ != nullptr) {
    const QVariantMap ui = top_->ui();
    state.topFolder = ui.value("folderPath").toString();
    state.topName = ui.value("topName").toString();
    state.topInstances = toolbox::topInstancesFromVariant(
        top_->exportInstanceSettings());
  }
  if (apb_ != nullptr) {
    const QVariantMap ui = apb_->ui();
    state.apbExcelPath = ui.value("excelPath").toString();
    state.apbModuleName = ui.value("moduleName").toString();
    state.apbSimEnabled = ui.value("simEnabled").toBool();
  }
  if (vpe_ != nullptr) {
    state.vpeInputPath = vpe_->ui().value("inputPath").toString();
  }
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    setStatus("작업 파일을 열 수 없습니다: " + file.errorString(), true);
    return;
  }
  const QByteArray data = toolbox::workspaceToJson(state);
  if (file.write(data) != data.size() || !file.commit()) {
    setStatus("작업 파일 저장 실패: " + file.errorString(), true);
    return;
  }
  setStatus("작업 상태를 저장했습니다: " + path, false);
}
