#include "backend/StAppController.h"
#include "backend/HierLoadBridge.h"

QVariantMap StAppController::load() const {
  return load_ != nullptr ? load_->map() : QVariantMap();
}

void StAppController::cancelLoad() {
  if (load_ != nullptr) { load_->cancel(); }
}

void StAppController::initLoadBridge() {
  connect(load_, &hierui::HierLoadBridge::changed, this,
          [this]() { emit loadChanged(); });
  connect(load_, &hierui::HierLoadBridge::finished, this,
          [this]() { finishLoad(false); });
  connect(load_, &hierui::HierLoadBridge::cancelled, this,
          [this]() { finishLoad(true); });
}

void StAppController::finishLoad(bool cancelled) {
  const QString src = pendingSource_;
  const bool fromHier = pendingFromHier_;
  const int serial = pendingSerial_;
  std::shared_ptr<sig::DesignGraph> sink = std::move(pendingGraph_);
  pendingSource_.clear();
  pendingFromHier_ = false;
  pendingSerial_ = -1;
  if (cancelled) {
    statusText_ = hasGraph_
        ? QStringLiteral("열기를 취소했습니다. 이전 상태를 유지합니다.")
        : QStringLiteral("열기를 취소했습니다.");
    pushUi();
    return;
  }
  std::shared_ptr<hv::HierarchyResult> res = load_->takeResult();
  if (!res) { return; }
  if (!res->ok || res->selectedTop.empty() || res->cancelled) {
    const QString cause = res->fatalError.empty()
        ? QStringLiteral("Top 후보가 %1개라 Top을 정할 수 없습니다.")
              .arg(static_cast<int>(res->topCandidates.size()))
        : QString::fromStdString(res->fatalError);
    failSettings(src, cause,
        QStringLiteral("Hierarchy Extractor에서 Top을 선택한 뒤 다시 여세요."));
    return;
  }
  sig::DesignGraph g;
  if (sink && !sink->instances.empty()) { g = std::move(*sink); }
  else { g = sig::graphFromHierarchy(*res); }
  graphSerial_ = fromHier ? serial : -1;
  if (fromHier) { autoTriedSerial_ = serial; }
  adoptGraph(std::move(g), fromHier, src);
  if (!fromHier && hier_ != nullptr) {
    // 같은 폴더를 Hierarchy Extractor에서 열면 재파싱 없이 이 결과를 쓴다.
    hv::ScanConfig used;
    used.inputs = {normalizePath(src).toStdString()};
    hier_->adoptSharedResult(*res, used);
  }
}
