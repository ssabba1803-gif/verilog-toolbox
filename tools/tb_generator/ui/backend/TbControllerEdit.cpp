#include "backend/TbAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include "generator/TbGenerator.h"

void TbAppController::regenerate() {
  if (!hasFile_) { return; }
  tb::TbGenOptions opt;
  opt.clockOverride = clockOverride_;
  opt.resetOverride = resetOverride_;
  opt.polarityOverride = polarityOverride_;
  opt.resetActiveLow = resetActiveLow_;
  const tb::TbGenResult res = tb::TbGenerator::generate(design_, opt);
  if (!res.ok) {
    errorText_ = res.error;
    clockName_ = clockOverride_.isEmpty() ? clockName_ : clockOverride_;
    resetName_ = resetOverride_.isEmpty() ? resetName_ : resetOverride_;
    code_.clear();
    codeReady_ = false;
    statusText_ = "테스트벤치를 만들지 못했습니다. 아래 오류 안내를 확인하세요.";
    return;
  }
  errorText_.clear();
  code_ = res.code;
  codeReady_ = true;
  clockName_ = res.clockName;
  resetName_ = res.resetName;
  resetActiveLow_ = res.resetActiveLow;
  const QString base = design_.moduleName.isEmpty()
      ? QStringLiteral("tb") : QString("tb_") + design_.moduleName;
  const QFileInfo info(inputPath_);
  suggestedUrl_ = QUrl::fromLocalFile(
      info.absolutePath() + "/" + base + ".v").toString();
}

void TbAppController::setClockName(const QString& name) {
  clockOverride_ = name.trimmed();
  regenerate();
  pushUi();
}

void TbAppController::setResetName(const QString& name) {
  resetOverride_ = name.trimmed();
  polarityOverride_ = false;
  regenerate();
  pushUi();
}

void TbAppController::setResetActiveLow(bool activeLow) {
  polarityOverride_ = true;
  resetActiveLow_ = activeLow;
  regenerate();
  pushUi();
}
