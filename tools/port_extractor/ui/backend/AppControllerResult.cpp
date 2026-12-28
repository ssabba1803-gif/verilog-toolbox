#include "VpeAppController.h"
#include <QFileInfo>

namespace {
QString fromStd(const std::string& s) {
  return QString::fromStdString(s);
}
}  // namespace

void VpeAppController::applyResult() {
  moduleNames_.clear();
  for (const vpe::ModuleInfo& m : result_.modules) {
    moduleNames_ << fromStd(m.name);
  }
  currentModule_ = 0;
  selectedRows_.clear();
  copyNote_.clear();
  if (!result_.modules.empty()) {
    preview_->setPorts(result_.modules[0].ports);
    moduleLabel_ = fromStd(result_.modules[0].name) + " · 포트 " +
        QString::number(result_.modules[0].ports.size()) + "개";
  }
  excelPath_ = fromStd(result_.outputs.xlsx);
  folderPath_ = saveDir_.isEmpty() ? QFileInfo(inputPath_).absolutePath()
                                   : saveDir_;
  int warns = 0;
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity == vpe::Severity::Warning) { ++warns; }
  }
  warningText_ = warns > 0
      ? QString("경고 %1건").arg(warns) : "";
  warningDetails_ = warns > 0 ? buildWarningText() : QString();
  errorText_.clear();
  statusText_ = result_.status == "ok" ? "완료" : "경고 있음";
  refreshTopUi();
  updateBlock();
}

void VpeAppController::showModule(int index) {
  if (index < 0 || index >= static_cast<int>(result_.modules.size())) {
    return;
  }
  currentModule_ = index;
  selectedRows_.clear();
  copyNote_.clear();
  const vpe::ModuleInfo& m = result_.modules[index];
  preview_->setPorts(m.ports);
  moduleLabel_ = fromStd(m.name) + " · 포트 " +
      QString::number(m.ports.size()) + "개";
  refreshTopUi();
  updateBlock();
  pushUi();
}
