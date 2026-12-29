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
    return;
  }
  applyBuild(out->build, false);
  if (out->l1Ran && out->buildOk) {
    verifyResult_ = out->l1;
    verifyCode_ = out->build.code;
    verifyName_ = topName_;
  }
  statusText_ = QString("파이프라인 %1 — %2")
                    .arg(pipeline_->overall(), pipeline_->summaryLine());
}
