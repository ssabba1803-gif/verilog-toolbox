#include "backend/TopPipeline.h"

void TopPipelineRunner::markRemainingCancelled() {
  for (int i = 0; i < kTopPipelineStepCount; ++i) {
    const QString s = statuses_.at(i);
    if (s == QLatin1String("PENDING") || s == QLatin1String("RUNNING")) {
      statuses_[i] = QStringLiteral("CANCELLED");
      details_[i] = QStringLiteral("사용자 중단");
    }
  }
}

void TopPipelineRunner::onLogLine(quint64 serial, const QString& line) {
  if (serial != serial_ || cancelRequested_) { return; }
  log_.append(line);
  emit changed();
}

void TopPipelineRunner::onWorkerFinished(quint64 serial) {
  if (serial != serial_ || !active_) { return; }
  active_ = false;
  const bool cancelled = cancelRequested_ ||
      (outcome_ && outcome_->cancelled);
  if (cancelled) {
    cancelRequested_ = true;
    finishCancelled(serial);
    return;
  }
  finishDone(serial);
}

void TopPipelineRunner::finishCancelled(quint64 serial) {
  state_ = QStringLiteral("cancelled");
  overall_ = QStringLiteral("CANCELLED");
  summary_ = QStringLiteral("CANCELLED");
  markRemainingCancelled();
  log_.append("■ 파이프라인 중단됨 (CANCELLED)");
  emit changed();
  emit finished(serial);
}

void TopPipelineRunner::finishDone(quint64 serial) {
  state_ = QStringLiteral("done");
  currentStep_ = -1;
  summary_ = buildSummary();
  bool fail = false;
  for (const QString& s : statuses_) {
    if (s == QLatin1String("FAIL")) { fail = true; }
  }
  overall_ = fail ? QStringLiteral("FAIL") : QStringLiteral("PASS");
  log_.append(QString("▶ 파이프라인 완료 — %1 · %2").arg(overall_, summary_));
  emit changed();
  emit finished(serial);
}
