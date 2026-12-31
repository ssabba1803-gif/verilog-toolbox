#include "VpeAppController.h"
#include <QFileInfo>
#include "../../core/file_guard/TempPaths.h"
#include "ErrorHint.h"
#include "Worker.h"

namespace {
QString fromStd(const std::string& s) { return QString::fromStdString(s); }
}  // namespace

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
    errorText_ = errorText_.isEmpty() ? buildErrorText() : errorText_;
    warningText_.clear();
    warningDetails_ = buildWarningText();
    preview_->setPorts({});
    block_.clear();
    moduleLabel_.clear();
    canSave_ = false;
    statusText_ = "오류";
    pushUi();
    return;
  }
  if (advanceAutoTop()) { return; }
  applyResult();
  canSave_ = true;
  screen_ = "result";
  const int ports = result_.modules.empty()
      ? 0 : static_cast<int>(result_.modules[0].ports.size());
  notifyToast(QString("실행 완료 · %1 추출됨 · 포트 %2개")
                  .arg(QFileInfo(inputPath_).fileName()).arg(ports));
}
