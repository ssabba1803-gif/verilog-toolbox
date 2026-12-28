#include "VpeAppController.h"

void VpeAppController::searchPorts(const QString& text) {
  selectedRows_.clear();
  preview_->setSearch(text);
}

void VpeAppController::openModuleChoice() {
  moduleChoiceOpen_ = true;
  candidates_.clear();
  for (const std::string& c : result_.candidateModules) {
    candidates_ << QString::fromStdString(c);
  }
  for (const vpe::ModuleInfo& m : result_.modules) {
    candidates_ << QString::fromStdString(m.name);
  }
  pushUi();
}
