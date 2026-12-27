#include "backend/ApbAppController.h"
#include <QClipboard>
#include <QGuiApplication>
#include "ErrorHint.h"
#include "sim/SimRunner.h"

void ApbAppController::setSimEnabled(bool enabled) {
  simEnabled_ = enabled;
  statusText_ = enabled
      ? QString("[시뮬레이션 검증] 켜짐 — RTL 생성 시 로컬 iverilog/vvp로 "
                "자동 검증합니다(기본 OFF).")
      : QString("[시뮬레이션 검증] 꺼짐(기본). RTL 생성만 합니다.");
  pushUi();
  if (enabled && codeReady_) { runSimCheck(); }
}

void ApbAppController::runSimCheck() {
  if (!codeReady_ || codeText_.isEmpty()) {
    simTitle_ = "시뮬레이션 실행 불가";
    simLog_ = "먼저 [RTL 생성]을 실행하세요.";
    simPass_ = false;
    simMissing_ = false;
    simDialogOpen_ = true;
    pushUi();
    return;
  }
  const apb::sim::SimRunResult res =
      apb::sim::runLocalSimulation(lastResult_.design, moduleName_, 60000);
  simMissing_ = !res.ran;
  simPass_ = res.pass;
  simTitle_ = res.title;
  simLog_ = res.log;
  simDialogOpen_ = true;
  if (!res.ran) {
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

void ApbAppController::loadWorkspace(const QString& excelPath,
                                     const QString& moduleName,
                                     bool simEnabled) {
  simEnabled_ = simEnabled;
  simDialogOpen_ = false;
  if (!moduleName.trimmed().isEmpty()) { setModuleName(moduleName); }
  if (!excelPath.trimmed().isEmpty()) { openFile(excelPath); }
  pushUi();
}
