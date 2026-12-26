#include "backend/VpeDiffController.h"
#include <QFileInfo>
#include "backend/ClipboardCopier.h"
#include "backend/PortDiffWorker.h"
#include "exporter/PortDiff.h"
#include "file_guard/TempPaths.h"

void VpeDiffController::runDiff() {
  if (busy_) { return; }
  errorText_.clear();
  copyNote_.clear();
  if (oldPath_.isEmpty() || newPath_.isEmpty()) {
    errorText_ = "이전 .v 파일과 새 .v 파일을 모두 선택하세요.";
    pushUi();
    return;
  }
  if (!QFileInfo::exists(oldPath_)) {
    errorText_ = "이전 파일을 찾을 수 없습니다: " + oldPath_;
    pushUi();
    return;
  }
  if (!QFileInfo::exists(newPath_)) {
    errorText_ = "새 파일을 찾을 수 없습니다: " + newPath_;
    pushUi();
    return;
  }
  busy_ = true;
  done_ = false;
  rows_.clear();
  summaryText_.clear();
  pushUi();
  worker_ = new PortDiffWorker(
      oldPath_, newPath_, QString::fromStdString(vpe::tempBaseDir()), this);
  connect(worker_, &QThread::finished, this, &VpeDiffController::onDiffDone);
  worker_->start();
}

void VpeDiffController::onDiffDone() {
  if (worker_ == nullptr) { return; }
  worker_->wait();
  result_ = worker_->result;
  worker_->deleteLater();
  worker_ = nullptr;
  busy_ = false;
  applyResult();
  pushUi();
}

void VpeDiffController::applyResult() {
  rows_.clear();
  if (!result_.ok) {
    done_ = false;
    errorText_ = QString::fromStdString(result_.error);
    summaryText_.clear();
    return;
  }
  errorText_.clear();
  done_ = true;
  for (const vpe::ChangeEntry& e : result_.changes) {
    QVariantMap m;
    m.insert("mark", QString::fromStdString(vpe::diffChangeMark(e.kind)));
    m.insert("kind", QString::fromUtf8(vpe::changeKindText(e.kind)));
    m.insert("module", QString::fromStdString(e.moduleName));
    m.insert("port", QString::fromStdString(e.portName));
    m.insert("before", QString::fromStdString(e.before));
    m.insert("after", QString::fromStdString(e.after));
    rows_.append(m);
  }
  const vpe::PortDiffSummary& s = result_.summary;
  summaryText_ = QString("추가 +%1 · 삭제 -%2 · 폭 변경 ~%3 · 방향 변경 !%4 "
                         "(포트 %5→%6, %7→%8)")
      .arg(s.added).arg(s.removed).arg(s.widthChanged)
      .arg(s.directionChanged)
      .arg(result_.oldPortCount).arg(result_.newPortCount)
      .arg(QString::fromStdString(result_.oldModule),
           QString::fromStdString(result_.newModule));
}

void VpeDiffController::copyDiff() {
  if (!done_) { return; }
  const std::string tsv = vpe::encodeDiffTsv(result_);
  const std::string html = vpe::encodeDiffHtml(result_);
  ClipboardCopier::copyRichText(QString::fromStdString(tsv),
                                QString::fromStdString(html));
  copyNote_ = QString("비교 결과 %1건을 클립보드에 복사했습니다(표 서식 포함).")
                  .arg(result_.changes.size());
  pushUi();
}
