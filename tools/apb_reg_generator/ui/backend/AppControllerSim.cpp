#include "backend/ApbAppController.h"
#include <QClipboard>
#include <QGuiApplication>
#include "ErrorHint.h"
#include "backend/SimWorker.h"
#include "sim/SimRunner.h"

namespace {
constexpr int kSimTimeoutMs = 60000;
}  // namespace

void ApbAppController::setSimEnabled(bool enabled) {
  simEnabled_ = enabled;
  statusText_ = enabled
      ? QString("[시뮬레이션 검증] 켜짐 — RTL 생성 시 로컬 iverilog/vvp로 "
                "자동 검증합니다(기본 OFF).")
      : QString("[시뮬레이션 검증] 꺼짐(기본). RTL 생성만 합니다.");
  pushUi();
  if (enabled && codeReady_) { runSimCheck(); }
}

// UI 스레드를 막지 않도록 워커 스레드에서 시뮬레이션을 실행한다.
void ApbAppController::runSimCheck() {
  if (simRunning_) { return; }
  if (!codeReady_ || codeText_.isEmpty()) {
    simTitle_ = "시뮬레이션 실행 불가";
    simLog_ = "먼저 [RTL 생성]을 실행하세요.";
    simPass_ = false;
    simMissing_ = false;
    simDialogOpen_ = true;
    pushUi();
    return;
  }
  simSerial_ += 1;
  simCancel_ = std::make_shared<std::atomic<bool>>(false);
  simRunning_ = true;
  simPass_ = false;
  simMissing_ = false;
  simTitle_ = QStringLiteral("시뮬레이션 실행 중");
  simLog_.clear();
  statusText_ = QStringLiteral(
      "시뮬레이션 실행 중… iverilog/vvp 검증 (중단 가능)");
  pushUi();
  simPool_.start(new SimWorkerTask(this, simSerial_, lastResult_.design,
                                   moduleName_, simCancel_, kSimTimeoutMs));
}

void ApbAppController::cancelSimCheck() {
  if (!simRunning_ || !simCancel_) { return; }
  simCancel_->store(true);
  statusText_ = QStringLiteral(
      "시뮬레이션 중단 요청 — 프로세스를 종료하는 중…");
  pushUi();
}

void ApbAppController::onSimFinished(quint64 serial,
                                     const apb::sim::SimRunResult& res) {
  if (serial != simSerial_) { return; }
  simRunning_ = false;
  simMissing_ = !res.ran;
  simPass_ = res.pass;
  simTitle_ = res.title;
  simLog_ = res.log;
  simDialogOpen_ = true;
  if (res.cancelled) {
    statusText_ = QStringLiteral("시뮬레이션을 중단했습니다.");
  } else if (!res.ran) {
    statusText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, "시뮬레이션 검증",
        "로컬 iverilog/vvp가 설치되어 있지 않습니다.",
        "Icarus Verilog(또는 OSS CAD Suite)를 설치한 뒤 [시뮬레이션 실행]을 "
        "다시 누르세요. RTL 생성·저장은 그대로 쓸 수 있습니다.");
  } else if (res.pass) {
    statusText_ = QString("시뮬레이션 PASS — checks %1, errors 0.")
                      .arg(res.checks);
  } else {
    statusText_ = "시뮬레이션 FAIL — 로그를 확인하세요.";
  }
  pushUi();
}

void ApbAppController::closeSimDialog() {
  simDialogOpen_ = false;
  pushUi();
}

void ApbAppController::copySimLog() {
  if (QGuiApplication::clipboard() != nullptr) {
    QGuiApplication::clipboard()->setText(simLog_);
  }
  statusText_ = "시뮬레이션 결과를 클립보드에 복사했습니다.";
  pushUi();
}
