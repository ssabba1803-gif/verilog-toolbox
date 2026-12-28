#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "backend/BatchWorker.h"
#include "file_guard/TempPaths.h"
#include "file_guard/TimeStamp.h"

void VpeFolderController::saveBatch() {
  if (busy_ || folder_.isEmpty()) { return; }
  std::vector<std::string> files;
  for (const Item& it : items_) {
    if (it.recognized && it.checked) { files.push_back(it.path.toStdString()); }
  }
  done_ = false;
  summaryText_.clear();
  failedText_.clear();
  warningText_.clear();
  successCount_ = 0;
  failedCount_ = 0;
  for (Item& it : items_) {
    it.status.clear();
    it.statusText.clear();
  }
  if (files.empty()) {
    progressText_ = "선택한 파일이 없습니다. 체크박스로 파일을 고르세요.";
    pushUi();
    return;
  }
  const QString outDir = outputDir_.isEmpty() ? folder_ : outputDir_;
  vpe::ExtractConfig cfg = baseConfig();
  cfg.outputDir = outDir.toStdString();
  batchTotal_ = static_cast<int>(files.size());
  busy_ = true;
  progressText_ = QString("저장 준비 중… 0/%1").arg(files.size());
  pushUi();
  worker_ = new BatchWorker(files, cfg,
      QString::fromStdString(vpe::tempBaseDir()),
      QString::fromStdString(vpe::nowStamp()), this);
  connect(worker_, &BatchWorker::progress,
          this, &VpeFolderController::onBatchProgress);
  connect(worker_, &QThread::finished,
          this, &VpeFolderController::onBatchDone);
  worker_->start();
}

void VpeFolderController::onBatchProgress(int done, int total,
                                          const QString& input) {
  if (!busy_) { return; }
  const QString name = QFileInfo(input).fileName();
  progressText_ = QString("저장 중 %1/%2 · %3").arg(done).arg(total).arg(name);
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
    return;
  }
  if (res.ok) {
    successCount_ = res.success;
    failedCount_ = res.failed;
    summaryText_ = QString("성공 %1건 / 실패 %2건")
                       .arg(res.success).arg(res.failed);
    failedText_ = failedLines(res);
    warningText_ = warningLines(res);
    applyBatchStatuses(res);
    progressText_ = QString("완료 · 출력 폴더: %1").arg(outputDir_);
  } else {
    failedCount_ = batchTotal_;
    summaryText_ = QString("성공 0건 / 실패 %1건").arg(batchTotal_);
    failedText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, folderName_,
        QString::fromStdString(res.error),
        "다시 시도하거나 출력 폴더를 바꿔 보세요.");
    progressText_ = "일괄 추출을 마치지 못했습니다";
  }
  pushUi();
}
