#include "backend/StAppController.h"
#include "backend/HierLoadBridge.h"
#include "tracer/GraphTraceHelpers.h"

void StAppController::connectFromCache() {
  if (hier_ == nullptr || !hier_->hasResult()) { return; }
  hv::ScanConfig cfg = hier_->lastConfig();
  cfg.collectConnections = true;  // 계층은 캐시, 연결 인덱스만 새로 만든다
  const QString root = QString::fromStdString(hier_->lastResult().rootDir);
  startGraphLoad(cfg, true, root, hier_->cacheSerial());
}

void StAppController::useHierarchyCache() {
  if (hier_ == nullptr || !hier_->hasResult()) {
    failSettings(QStringLiteral("Hierarchy 캐시"),
        QStringLiteral("Hierarchy Extractor에서 먼저 폴더를 열어 추출하세요."),
        QStringLiteral("Hierarchy Extractor에서 [폴더 열기] 후 이 버튼을 "
                       "누르세요."));
    return;
  }
  if (!hier_->lastResult().connectReady) {
    // Hierarchy가 계층만 뽑아 둔 상태: 연결 인덱스를 백그라운드로 만든다.
    connectFromCache();
    return;
  }
  const double t0 = sig::steadyNowMs();
  sig::DesignGraph g = sig::graphFromHierarchy(hier_->lastResult());
  const double dt = sig::steadyNowMs() - t0;
  graphSerial_ = hier_->cacheSerial();
  const QString label = QString::fromStdString(hier_->lastResult().rootDir);
  adoptGraph(std::move(g), true, label);
  statusText_ = QStringLiteral("Hierarchy 캐시에서 즉시 연결(재파싱 0회) · "
                               "변환 %1 ms · 신호 %2개")
      .arg(QString::number(dt, 'f', 1))
      .arg(static_cast<int>(signalList_.size()));
  pushUi();
}

void StAppController::autoUseHierarchyCache() {
  if (hier_ == nullptr) { return; }
  if (hier_->isLoading()) { return; }
  if (load_ != nullptr && load_->busy()) { return; }
  if (!hier_->hasResult()) { return; }
  if (hasGraph_ && !usingHier_) { return; }
  if (hasGraph_ && graphSerial_ == hier_->cacheSerial()) { return; }
  const bool ready = hier_->lastResult().connectReady;
  if (!ready && autoTriedSerial_ == hier_->cacheSerial()) { return; }
  if (!ready) {
    autoTriedSerial_ = hier_->cacheSerial();
    connectFromCache();
    return;
  }
  useHierarchyCache();
}
