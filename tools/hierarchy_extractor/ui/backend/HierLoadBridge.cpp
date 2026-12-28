#include "backend/HierLoadBridge.h"

namespace hierui {

HierLoadBridge::HierLoadBridge(QObject* parent) : QObject(parent) {
  tick_.setInterval(100);
  connect(&tick_, &QTimer::timeout, this, &HierLoadBridge::onTick);
  connect(&loader_, &HierLoader::progressed, this,
          &HierLoadBridge::onProgress);
  connect(&loader_, &HierLoader::finished, this,
          &HierLoadBridge::onFinished);
}

std::shared_ptr<hv::HierarchyResult> HierLoadBridge::takeResult() {
  return std::move(result_);
}

void HierLoadBridge::begin(const hv::ScanConfig& cfg, HierLoader::PostFn post) {
  if (loader_.busy()) { loader_.cancel(); }
  result_.reset();
  ui_.begin();
  clock_.start();
  tick_.start();
  loader_.start(cfg, std::move(post));
  emit changed();
}

void HierLoadBridge::cancel() {
  if (!loader_.busy()) { return; }
  loader_.cancel();
  tick_.stop();
  ui_.finishCancelled();
  emit changed();
  emit cancelled();
}

void HierLoadBridge::onProgress(const hv::LoadProgress& p) {
  ui_.applyProgress(p);
  emit changed();
}

void HierLoadBridge::onFinished(std::shared_ptr<hv::HierarchyResult> res) {
  tick_.stop();
  // Top 후보가 여러 개라 아직 미선택인 경우도 정상 로딩이다(사용자가 고름).
  const bool hasOutcome = res != nullptr &&
      (!res->selectedTop.empty() || !res->topCandidates.empty());
  const bool good = res != nullptr && res->ok && !res->cancelled &&
                    hasOutcome;
  if (good) {
    ui_.finishDone(static_cast<int>(res->sourceFiles.size()),
                   static_cast<int>(res->moduleDefs.size()),
                   static_cast<double>(clock_.elapsed()));
  } else {
    ui_.finishFailed();
  }
  result_ = std::move(res);
  emit changed();
  emit finished();
}

void HierLoadBridge::onTick() {
  ui_.tick(static_cast<double>(clock_.elapsed()));
  emit changed();
}

}  // namespace hierui
