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
  vpe::BatchTopOptions top;
  const bool useTop =
      !topPlan_.topModule.empty() && !topPlan_.instances.empty();
  if (useTop) {
    top.topFile = topPlan_.topFile;
    top.topModule = topPlan_.topModule;
    top.instances = topPlan_.instances;
  }
  batchTotal_ = static_cast<int>(files.size());
  busy_ = true;
  progressText_ = QString("저장 준비 중… 0/%1").arg(files.size());
  pushUi();
  worker_ = new BatchWorker(files, cfg,
      QString::fromStdString(vpe::tempBaseDir()),
      QString::fromStdString(vpe::nowStamp()), this, top, useTop);
  connect(worker_, &BatchWorker::progress,
          this, &VpeFolderController::onBatchProgress);
  connect(worker_, &QThread::finished,
          this, &VpeFolderController::onBatchDone);
  worker_->start();
}
