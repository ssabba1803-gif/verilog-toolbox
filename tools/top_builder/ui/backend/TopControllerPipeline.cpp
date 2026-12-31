#include "backend/TopAppController.h"
#include "backend/TopPipeline.h"

void TopAppController::startPipeline() {
  if (!hasFolder_ || folderPath_.isEmpty()) {
    statusText_ = "먼저 엑셀 폴더를 열어 주세요.";
    pushUi();
    return;
  }
  if (pipeline_->active()) { return; }
  TopPipelineInput input;
  input.folderPath = folderPath_;
  input.topName = topName_;
  input.opts = instOpts_;
  input.edits = rowEdits_;
  errorText_.clear();
  errorDialogOpen_ = false;
  setNotice(QString(), QString());
  statusText_ = "파이프라인 실행 중…";
  pipeline_->start(input);
}

void TopAppController::stopPipeline() {
  pipeline_->stop();
}

void TopAppController::setPipelineStepDelayForTest(int ms) {
  pipeline_->setStepDelayMs(ms);
}

void TopAppController::setSimToolsAvailableForTest(bool available) {
  toolbox::SimTools tools;
  pipeline_->setToolsOverride(tools, !available);
}

void TopAppController::onPipelineChanged() {
  pushUi();
}

void TopAppController::onPipelineFinished(quint64 serial) {
  applyPipelineOutcome(serial);
  pushUi();
}

void TopAppController::applyPipelineOutcome(quint64 serial) {
  const auto out = pipeline_->outcome();
  if (!out || out->serial != serial) { return; }
  if (out->folderPath != folderPath_) {
    pipeline_->resetToIdle();
    return;
  }
  if (out->cancelled || pipeline_->cancelRequested()) {
    statusText_ = "파이프라인 중단됨 (CANCELLED) — ▶를 누르면 현재 경로 "
                  "Excel을 다시 불러와 재실행합니다.";
    setNotice("error", "실행 중단됨 (CANCELLED)");
    return;
  }
  applyBuild(out->build, false);
  statusText_ = QString("파이프라인 %1 — %2")
                    .arg(pipeline_->overall(), pipeline_->summaryLine());
  if (out->build.ok && out->build.errors.isEmpty()) {
    setNotice("ok", QString("실행 완료 · Top 파일 생성됨 (%1.v)")
                         .arg(topName_));
  } else {
    setNotice("error", QString("실행 실패 — 오류 %1건 · Top Verilog 생성 차단")
                            .arg(out->build.errors.size()));
  }
}
