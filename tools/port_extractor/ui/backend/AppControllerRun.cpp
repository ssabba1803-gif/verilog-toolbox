#include "VpeAppController.h"
#include <QFileInfo>
#include <QUrl>
#include "../../core/file_guard/TempPaths.h"
#include "ErrorHint.h"
#include "Worker.h"

namespace {
QString fromStd(const std::string& s) { return QString::fromStdString(s); }
}  // namespace

void VpeAppController::startPath(const QString& path) {
  if (busy_) { return; }
  QString local = path;
  if (local.startsWith("file://")) { local = QUrl(local).toLocalFile(); }
  if (!QFileInfo::exists(local)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(local).fileName(),
        "파일을 찾을 수 없습니다(이동/삭제됨).",
        "파일 경로를 확인하고 다시 선택해 주세요.");
    appendLog(errorText_);
    pushUi();
    return;
  }
  inputPath_ = local;
  recent_.add(local);
  reloadNote_.clear();
  if (autoReload_) { watcher_.watchFile(local); }
  else { watcher_.clear(); }
  settings_.setLastDir(QFileInfo(local).absolutePath());
  config_ = buildConfig(local);
  resetSteps();
  screen_ = "progress";
  errorText_.clear();
  warningText_.clear();
  excelPath_.clear();
  folderPath_.clear();
  canSave_ = false;
  selectedRows_.clear();
  copyNote_.clear();
  appendLog("분석 시작: " + local);
  startWorker(local, config_);
}

void VpeAppController::startWorker(const QString& path,
                                const vpe::ExtractConfig& cfg) {
  busy_ = true;
  worker_ = new Worker(path, cfg, fromStd(vpe::tempBaseDir()), this);
  connect(worker_, &Worker::step, this, &VpeAppController::onStep);
  connect(worker_, &QThread::finished, this, &VpeAppController::onWorkerDone);
  worker_->start();
  pushUi();
  emit stepsChanged();
}

void VpeAppController::onStep(int index, const QString& state) {
  setStep(index, state);
  appendLog(QString("[%1] %2").arg(index + 1).arg(state));
  pushUi();
  emit stepsChanged();
}

void VpeAppController::onWorkerDone() {
  if (worker_ == nullptr) { return; }
  worker_->wait();  // finished 신호 직후 스레드가 아직 정리 중일 수 있다.
  busy_ = false;
  result_ = worker_->result;
  if (!worker_->errorText.isEmpty()) { errorText_ = worker_->errorText; }
  worker_->deleteLater();
  worker_ = nullptr;
  if (result_.needsModuleChoice || result_.modules.size() > 1) {
    openModuleChoice();
    return;
  }
  if (result_.status == "error") {
    screen_ = "result";
    errorText_ = errorText_.isEmpty() ? firstErrorMessage() : errorText_;
    statusText_ = "오류";
    pendingReloadNote_ = false;
    pushUi();
    return;
  }
  applyResult();
  canSave_ = true;
  screen_ = "result";
  notifyReloadDone();
  if (!reloadNote_.isEmpty()) { statusText_ = reloadNote_; }
  pushUi();
}
