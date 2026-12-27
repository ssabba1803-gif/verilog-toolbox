#include "WorkspaceController.h"
#include <QFile>
#include <QFileInfo>
#include <QStringList>
#include <QUrl>
#include "backend/ApbAppController.h"
#include "backend/TopAppController.h"
#include "backend/VpeAppController.h"

void WorkspaceController::loadWorkspace(const QString& pathOrUrl) {
  const QUrl url(pathOrUrl);
  const QString path = url.isLocalFile() ? url.toLocalFile() : pathOrUrl;
  if (path.isEmpty()) {
    setStatus("불러올 작업 파일 경로가 비어 있습니다.", true);
    return;
  }
  QFile file(path);
  if (!file.exists()) {
    setStatus("작업 파일을 찾을 수 없습니다: " + path, true);
    return;
  }
  if (QFileInfo(path).size() > toolbox::kMaxWorkspaceBytes) {
    setStatus("작업 파일이 너무 큽니다(최대 64KB).", true);
    return;
  }
  if (!file.open(QIODevice::ReadOnly)) {
    setStatus("작업 파일을 열 수 없습니다: " + file.errorString(), true);
    return;
  }
  const QByteArray data = file.readAll();
  file.close();
  toolbox::WorkspaceState state;
  QString error;
  if (!toolbox::workspaceFromJson(data, state, error)) {
    setStatus(error, true);
    return;
  }
  QStringList missing;
  if (!state.topFolder.isEmpty() &&
      !QFileInfo::exists(state.topFolder)) {
    missing << "Top 폴더";
  }
  if (!state.apbExcelPath.isEmpty() &&
      !QFileInfo::exists(state.apbExcelPath)) {
    missing << "APB Excel";
  }
  if (!state.vpeInputPath.isEmpty() &&
      !QFileInfo::exists(state.vpeInputPath)) {
    missing << "Port Extractor 파일";
  }
  if (top_ != nullptr) {
    top_->applyInstanceSettings(
        toolbox::topInstancesToVariant(state.topInstances));
    top_->setTopName(state.topName);
  }
  if (top_ != nullptr && !state.topFolder.isEmpty()) {
    top_->openFolder(state.topFolder);
  }
  if (apb_ != nullptr) {
    apb_->loadWorkspace(state.apbExcelPath, state.apbModuleName,
                        state.apbSimEnabled);
  }
  if (vpe_ != nullptr && !state.vpeInputPath.isEmpty()) {
    vpe_->startPath(state.vpeInputPath);
  }
  if (missing.isEmpty()) {
    setStatus("작업 상태를 불러왔습니다: " + path, false);
    return;
  }
  setStatus("일부 경로를 찾지 못했습니다(각 도구 화면의 안내 확인): " +
                missing.join(", "),
            true);
}
