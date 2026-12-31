#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "SettingsStore.h"
#include "backend/BatchWorker.h"

void VpeFolderController::onBatchProgress(int done, int total,
                                          const QString& input) {
  if (!busy_) { return; }
  const QString name = QFileInfo(input).fileName();
  progressText_ =
      QString("저장 중 %1/%2 · %3").arg(done).arg(total).arg(name);
  pushUi();
}

void VpeFolderController::onBatchDone() {
  if (worker_ == nullptr) { return; }
  worker_->wait();
  const vpe::BatchResult res = worker_->result;
  const QString workerErr = worker_->errorText;
  worker_->deleteLater();
  worker_ = nullptr;
  busy_ = false;
  done_ = true;
  if (!workerErr.isEmpty()) {
    failedCount_ = batchTotal_;
    summaryText_ = QString("성공 0건 / 실패 %1건").arg(batchTotal_);
    failedText_ = workerErr;
    progressText_ = "일괄 추출을 마치지 못했습니다";
    pushUi();
    emit toastRequested("실행 실패 · " + workerErr, false);
    return;
  }
  QString doneToast;
  if (res.ok) {
    successCount_ = res.success;
    failedCount_ = res.failed;
    summaryText_ = QString("성공 %1건 / 실패 %2건")
                       .arg(res.success).arg(res.failed);
    failedText_ = failedLines(res);
    warningText_ = warningLines(res);
    applyBatchStatuses(res);
    progressText_ = QString("완료 · 출력 폴더: %1").arg(outputDir_);
    doneToast = res.success > 0
        ? QString("저장 완료 · %1개 파일 추출·저장됨 · %2")
              .arg(res.success).arg(outputDir_)
        : QString();
  } else {
    failedCount_ = batchTotal_;
    summaryText_ = QString("성공 0건 / 실패 %1건").arg(batchTotal_);
    failedText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, folderName_,
        QString::fromStdString(res.error),
        "다시 시도하거나 출력 폴더를 확인해 보세요.");
    progressText_ = "일괄 추출을 마치지 못했습니다";
    emit toastRequested("실행 실패 · " + folderName_, false);
  }
  if (res.ok && res.success > 0 && settings_ != nullptr) {
    settings_->setOutputDir(outputDir_);
  }
  pushUi();
  if (!doneToast.isEmpty()) { emit toastRequested(doneToast, true); }
}
