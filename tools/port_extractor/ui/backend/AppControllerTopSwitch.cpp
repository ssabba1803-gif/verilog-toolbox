#include "VpeAppController.h"
#include <cstddef>
#include <string>
#include "../../core/parser/TopLinkApply.h"

void VpeAppController::refreshTopUi() {
  top_.refresh(result_, currentModule_);
}

void VpeAppController::chooseTopInstance(int index) {
  if (busy_) { return; }
  if (currentModule_ < 0 ||
      currentModule_ >= static_cast<int>(result_.modules.size())) {
    return;
  }
  vpe::ModuleInfo& m = result_.modules[static_cast<size_t>(currentModule_)];
  vpe::ModuleTopLink* link = nullptr;
  for (vpe::ModuleTopLink& l : result_.topLinks) {
    if (l.moduleName == m.name) {
      link = &l;
      break;
    }
  }
  if (link == nullptr) { return; }
  if (index < 0 || index >= static_cast<int>(link->instances.size())) {
    return;
  }
  if (link->selected != index) {
    link->selected = index;
    vpe::applyTopLink(*link, m);
    preview_->setPorts(m.ports);
    const QString mod = QString::fromStdString(m.name);
    const vpe::TopInstanceLink& inst =
        link->instances[static_cast<size_t>(index)];
    const QString path = QString::fromStdString(inst.path);
    top_.choice[mod] = path;
    config_.topInstanceChoice[m.name] = path.toStdString();
    appendLog("Top 인스턴스 선택: " + path);
  }
  refreshTopUi();
  updateBlock();
  pushUi();
}
