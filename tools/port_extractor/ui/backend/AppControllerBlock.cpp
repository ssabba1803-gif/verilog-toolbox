#include "VpeAppController.h"
#include <cstddef>
#include <string>
#include "ErrorHint.h"

namespace {
QString selectedInst(const vpe::ExtractResult& res,
                     const VpeTopLinkUi& top, const std::string& mod) {
  for (const vpe::ModuleTopLink& l : res.topLinks) {
    if (l.moduleName != mod || l.instances.empty()) { continue; }
    int idx = l.selected;
    if (idx < 0 || idx >= static_cast<int>(l.instances.size())) { idx = 0; }
    return QString::fromStdString(
        l.instances[static_cast<size_t>(idx)].path);
  }
  return top.choice.value(QString::fromStdString(mod));
}
}  // namespace

void VpeAppController::updateBlock() {
  if (result_.modules.empty() || currentModule_ < 0 ||
      currentModule_ >= static_cast<int>(result_.modules.size())) {
    block_.clear();
    return;
  }
  const vpe::ModuleInfo& m =
      result_.modules[static_cast<size_t>(currentModule_)];
  block_.update(m, selectedInst(result_, top_, m.name));
}

void VpeAppController::focusPort(int visibleRow) {
  const int src = visibleRow < 0 ? -1 : preview_->sourceRow(visibleRow);
  block_.setActivePort(src);
  pushUi();
}

void VpeAppController::copyBlockSvg() {
  if (block_.copySvg(copyNote_)) {
    errorText_.clear();
    pushUi();
    return;
  }
  copyNote_.clear();
  errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
      QStringLiteral("블록도 미리보기"),
      QStringLiteral("먼저 Verilog 파일에서 포트를 추출하세요."),
      QStringLiteral("파일을 열면 4:3 블록도가 자동으로 만들어집니다."));
  pushUi();
}
