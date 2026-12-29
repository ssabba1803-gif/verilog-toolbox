#include <QDir>
#include "backend/TopPipeline.h"
#include "backend/TopPipelineInternal.h"

TopPipelineRunner::TopPipelineRunner(QObject* parent) : QObject(parent) {
  pool_.setMaxThreadCount(1);
  resetSteps();
  connect(this, &TopPipelineRunner::stepStarted,
          this, &TopPipelineRunner::onStepStarted, Qt::QueuedConnection);
  connect(this, &TopPipelineRunner::stepDone,
          this, &TopPipelineRunner::onStepDone, Qt::QueuedConnection);
  connect(this, &TopPipelineRunner::logLine,
          this, &TopPipelineRunner::onLogLine, Qt::QueuedConnection);
  connect(this, &TopPipelineRunner::workerFinished,
          this, &TopPipelineRunner::onWorkerFinished, Qt::QueuedConnection);
}

TopPipelineRunner::~TopPipelineRunner() {
  shutdown();
}

void TopPipelineRunner::shutdown() {
  if (!active_) { return; }
  blockSignals(true);
  if (cancel_) { cancel_->store(true); }
  // 워커가 완전히 끝날 때까지 기다린 뒤에 파괴한다(QPointer 통지 포함).
  pool_.waitForDone(-1);
  active_ = false;
}

void TopPipelineRunner::resetSteps() {
  labels_ = {QStringLiteral("엑셀 다시 읽기"),
             QStringLiteral("Top Verilog 생성"),
             QStringLiteral("L1 정적 검증"),
             QStringLiteral("L2 스텁 시뮬레이션"),
             QStringLiteral("외부 top.v 검증")};
  statuses_.fill(QStringLiteral("PENDING"), kTopPipelineStepCount);
  details_.fill(QString(), kTopPipelineStepCount);
  currentStep_ = -1;
}

void TopPipelineRunner::resetToIdle() {
  if (active_) { return; }
  resetSteps();
  state_ = QStringLiteral("idle");
  overall_.clear();
  summary_.clear();
  log_.clear();
  cancelRequested_ = false;
  outcome_.reset();
}

void TopPipelineRunner::setToolsOverride(const toolbox::SimTools& tools,
                                         bool enabled) {
  toolsOverride_ = tools;
  useToolsOverride_ = enabled;
}

void TopPipelineRunner::start(const TopPipelineInput& input) {
  if (active_) { return; }
  serial_ += 1;
  cancel_ = std::make_shared<std::atomic<bool>>(false);
  outcome_ = std::make_shared<TopPipelineOutcome>();
  outcome_->serial = serial_;
  outcome_->folderPath = input.folderPath;
  resetSteps();
  state_ = QStringLiteral("running");
  overall_.clear();
  summary_.clear();
  cancelRequested_ = false;
  active_ = true;
  log_.clear();
  log_.append("▶ 파이프라인 시작 — " +
              QDir(input.folderPath).dirName());
  const toolbox::SimTools tools =
      useToolsOverride_ ? toolsOverride_ : toolbox::locateSimTools();
  pool_.start(new TopPipelineTask(this, serial_, input, cancel_, outcome_,
                                  tools, stepDelayMs_));
  emit changed();
}

void TopPipelineRunner::stop() {
  if (!active_ || cancelRequested_) { return; }
  cancelRequested_ = true;
  if (cancel_) { cancel_->store(true); }
  state_ = QStringLiteral("cancelled");
  const bool running = currentStep_ >= 0 &&
      currentStep_ < kTopPipelineStepCount &&
      statuses_.at(currentStep_) == QLatin1String("RUNNING");
  if (running) {
    statuses_[currentStep_] = QStringLiteral("CANCELLED");
    details_[currentStep_] = QStringLiteral("사용자 중단");
  }
  markRemainingCancelled();
  log_.append("■ 중단 요청 — 실행 중인 단계를 안전하게 종료합니다");
  emit changed();
}

void TopPipelineRunner::onStepStarted(quint64 serial, int index) {
  const bool bad = serial != serial_ || index < 0 ||
      index >= kTopPipelineStepCount;
  if (bad) { return; }
  if (cancelRequested_) { return; }
  currentStep_ = index;
  statuses_[index] = QStringLiteral("RUNNING");
  details_[index].clear();
  emit changed();
}

void TopPipelineRunner::onStepDone(quint64 serial, int index,
                                   const QString& status,
                                   const QString& detail) {
  const bool bad = serial != serial_ || index < 0 ||
      index >= kTopPipelineStepCount;
  if (bad) { return; }
  if (cancelRequested_) { return; }
  statuses_[index] = status;
  details_[index] = detail;
  log_.append(stepLine(index, status, detail));
  emit changed();
}
