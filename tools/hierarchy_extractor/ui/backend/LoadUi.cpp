#include "backend/LoadUi.h"
#include <QStringList>
#include "backend/LoadUiText.h"

namespace hierui {
void LoadUi::begin() {
  active_ = true;
  state_ = QStringLiteral("loading");
  stage_ = 0;
  detail_ = QStringLiteral("폴더를 살펴보는 중…");
  elapsedMs_ = 0.0;
  fraction_ = 0.0;
  files_ = 0;
  sources_ = 0;
  modules_ = 0;
  instances_ = 0;
  signals_ = 0;
  doneText_.clear();
}

QString LoadUi::composeDetail(const hv::LoadProgress& p) const {
  if (p.stage == hv::ProgressStage::Scan) {
    return files_ > 0
        ? QStringLiteral("Verilog 파일 %1개 찾음").arg(loadGrouped(files_))
        : QStringLiteral("폴더를 살펴보는 중…");
  }
  QString text = QString::fromStdString(p.detail);
  if (text.isEmpty()) { text = QStringLiteral("처리 중…"); }
  QStringList parts;
  if (modules_ > 0) {
    parts << QStringLiteral("모듈 %1").arg(loadGrouped(modules_));
  }
  if (instances_ > 0) {
    parts << QStringLiteral("인스턴스 %1").arg(loadGrouped(instances_));
  }
  if (signals_ > 0) {
    parts << QStringLiteral("신호 %1").arg(loadGrouped(signals_));
  }
  if (parts.isEmpty()) { return text; }
  return text + QStringLiteral(" · ") + parts.join(QStringLiteral(" · "));
}

void LoadUi::applyProgress(const hv::LoadProgress& p) {
  if (!active_) { return; }
  const int st = static_cast<int>(p.stage);
  if (st > 2) { return; }
  stage_ = st;
  if (p.filesFound > 0) { files_ = p.filesFound; }
  if (p.sourceCount > 0) { sources_ = p.sourceCount; }
  if (p.moduleCount > 0) { modules_ = p.moduleCount; }
  if (p.instanceCount > 0) { instances_ = p.instanceCount; }
  if (p.signalCount > 0) { signals_ = p.signalCount; }
  if (st == 1) { fraction_ = 0.15; }
  if (st == 2) { fraction_ = 0.70; }
  if (p.elapsedMs > elapsedMs_) { elapsedMs_ = p.elapsedMs; }
  detail_ = composeDetail(p);
}

void LoadUi::tick(double elapsedMs) {
  if (!active_) { return; }
  if (elapsedMs > elapsedMs_) { elapsedMs_ = elapsedMs; }
}

void LoadUi::finishDone(int files, int modules, double elapsedMs) {
  active_ = false;
  state_ = QStringLiteral("done");
  stage_ = 3;
  elapsedMs_ = elapsedMs;
  fraction_ = 1.0;
  detail_.clear();
  files_ = files;
  modules_ = modules;
  doneText_ = QStringLiteral("완료 · %1개 파일 · %2개 모듈 · %3")
      .arg(loadGrouped(files))
      .arg(loadGrouped(modules))
      .arg(loadSeconds(elapsedMs));
}

void LoadUi::finishCancelled() {
  active_ = false;
  state_ = QStringLiteral("cancelled");
  doneText_ = QStringLiteral("취소됨 · 이전 상태를 유지합니다");
}
void LoadUi::finishFailed() {
  active_ = false;
  state_ = QStringLiteral("failed");
  doneText_ = QStringLiteral("불러오지 못했습니다");
}

}  // namespace hierui
