#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include <QStringList>
#include <string>
#include <vector>
#include "exporter/SaveName.h"
#include "file_guard/TempPaths.h"
#include "pipeline/FolderTop.h"

namespace {
// 사용자가 Top "미사용"을 고른 경우(자동 선택과 구분하기 위한 값).
const char* kNoTop = "__none__";
}  // namespace

// 폴더 안 .v/.sv들을 해석해 Top 후보와 인스턴스 매칭을 다시 계산한다.
void VpeFolderController::applyTopPlan(const QString& wantTop) {
  std::vector<std::string> inputs;
  for (const Item& it : items_) {
    if (it.recognized) { inputs.push_back(it.path.toStdString()); }
  }
  topPlan_ = vpe::FolderTopPlan{};
  if (inputs.empty()) {
    topChoice_.clear();
    return;
  }
  std::vector<std::string> dirs;
  for (const QString& d : headerDirs_) { dirs.push_back(d.toStdString()); }
  if (!folder_.isEmpty()) { dirs.push_back(folder_.toStdString()); }
  const vpe::ExtractConfig base = baseConfig();
  topPlan_ = vpe::analyzeFolderTop(inputs, dirs, base, vpe::tempBaseDir(),
                                   wantTop.toStdString());
  topChoice_ = QString::fromStdString(topPlan_.topModule);
  if (wantTop.isEmpty()) {
    topAuto_ = topChoice_;
  }
  const std::string topPath = topPlan_.topFile;
  const bool hasTop = !topPlan_.topModule.empty();
  for (Item& it : items_) {
    const QString oldRole = it.topRole;
    it.topRole.clear();
    it.topBadge.clear();
    it.outputNames.clear();
    if (!it.recognized) { continue; }
    if (hasTop && it.path.toStdString() == topPath) {
      it.topRole = "top";
      it.topBadge = "Top 기준 파일 (제외)";
      it.checked = false;
      continue;
    }
    if (oldRole == "top") { it.checked = true; }
    QStringList outs;
    for (const vpe::FolderTopInstance& inst : topPlan_.instances) {
      if (inst.sourceFile != it.path.toStdString()) { continue; }
      outs << QString::fromStdString(
                  vpe::sanitizeFileStem(inst.instancePath)) + ".xlsx";
    }
    if (!outs.isEmpty()) {
      it.topRole = "matched";
      it.topBadge = QStringLiteral("Top 매칭 · %1개").arg(outs.size());
      it.outputNames = outs.join(", ");
      continue;
    }
    if (hasTop) {
      it.topRole = "unmatched";
      it.topBadge = "Top 미매칭";
    }
    it.outputNames =
        QFileInfo(it.name).completeBaseName() + "_ports.xlsx";
  }
  refreshPreviewSelection();
}

void VpeFolderController::setTopChoice(const QString& module) {
  if (busy_) { return; }
  const QString want =
      module.isEmpty() ? QString::fromLatin1(kNoTop) : module;
  applyTopPlan(want);
  pushUi();
}
