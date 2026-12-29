#include "VpeAppController.h"
#include <QFileInfo>
#include "VpeFolderController.h"

void VpeAppController::chooseModule(const QString& name) {
  if (busy_) { return; }
  moduleChoiceOpen_ = false;
  resetAutoTop();
  config_ = buildConfig(inputPath_);
  config_.topModules = {name.toStdString()};
  resetSteps();
  screen_ = "progress";
  startWorker(inputPath_, config_);
}

void VpeAppController::recompute() {
  if (busy_ || inputPath_.isEmpty()) { return; }
  vpe::ExtractConfig cfg = buildConfig(inputPath_);
  for (const vpe::ModuleInfo& m : result_.modules) {
    cfg.topModules.push_back(m.name);
  }
  config_ = cfg;
  resetSteps();
  screen_ = "progress";
  startWorker(inputPath_, config_);
}

void VpeAppController::reset() {
  if (busy_) { return; }
  if (folder_->ui().value("busy").toBool()) { return; }
  folder_->reset();
  screen_ = "drop";
  inputPath_.clear();
  result_ = vpe::ExtractResult{};
  preview_->setPorts({});
  block_.clear();
  errorText_.clear();
  warningText_.clear();
  warningDetails_.clear();
  moduleLabel_.clear(); moduleNames_.clear();
  moduleChoiceOpen_ = false;
  resetAutoTop();
  top_.choice.clear();
  excelPath_.clear();
  folderPath_.clear();
  canSave_ = false;
  selectedRows_.clear();
  copyNote_.clear();
  resetSteps();
  statusText_ = "파일을 선택하거나 끌어다 놓으세요";
  pushUi();
  emit stepsChanged();
}

