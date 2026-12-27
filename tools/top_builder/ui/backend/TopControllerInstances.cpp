#include "backend/TopAppController.h"
#include "backend/TopInstanceUtil.h"
#include "builder/TopBuilder.h"

void TopAppController::optionChanged(const QString& fileName) {
  (void)fileName;
  if (!hasFolder_) {
    statusText_ = "폴더를 연 뒤 모듈별 인스턴스를 바꿀 수 있습니다.";
    pushUi();
    return;
  }
  applyBuild(top::buildFromFolder(folderPath_, topName_, instOpts_,
                                  rowEdits_));
  pruneOptions();
}

void TopAppController::duplicateInstance(const QString& fileName) {
  top::InstanceOptions& o =
      instctl::ensureOption(instOpts_, fileName);
  if (o.count >= top::kMaxInstancesPerModule) {
    statusText_ = QString("인스턴스는 모듈당 최대 %1개까지 만들 수 있습니다.")
                      .arg(top::kMaxInstancesPerModule);
    pushUi();
    return;
  }
  o.count += 1;
  optionChanged(fileName);
}

void TopAppController::removeInstance(const QString& fileName) {
  top::InstanceOptions& o = instctl::ensureOption(instOpts_, fileName);
  if (o.count <= 1) { return; }
  o.count -= 1;
  while (o.names.size() > o.count) { o.names.removeLast(); }
  optionChanged(fileName);
}
