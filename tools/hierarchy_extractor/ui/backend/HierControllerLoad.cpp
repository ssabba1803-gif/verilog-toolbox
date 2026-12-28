#include "backend/HierAppController.h"
#include <QDir>
#include <memory>
#include "backend/HierLoadBridge.h"
#include "backend/HierTreeModel.h"

HierAppController::HierAppController(QObject* parent) : QObject(parent) {
  load_ = new hierui::HierLoadBridge(this);
  treeModel_ = new hierui::HierTreeModel(this);
  connect(load_, &hierui::HierLoadBridge::changed, this,
          [this]() { emit loadChanged(); });
  connect(load_, &hierui::HierLoadBridge::finished, this,
          [this]() { finishLoad(false); });
  connect(load_, &hierui::HierLoadBridge::cancelled, this,
          [this]() { finishLoad(true); });
  statusText_ = QStringLiteral(
      "① RTL 폴더(.v/.sv) · .f filelist · 여러 파일을 여세요. "
      "헤더(.vh/.svh) 폴더는 자동 +incdir+로 등록됩니다.");
  pushUi();
}

QVariantMap HierAppController::load() const {
  return load_ != nullptr ? load_->map() : QVariantMap();
}

bool HierAppController::isLoading() const {
  return load_ != nullptr && load_->busy();
}

void HierAppController::cancelLoad() {
  if (load_ != nullptr) { load_->cancel(); }
}

void HierAppController::finishLoad(bool cancelled) {
  if (cancelled) {
    statusText_ = result_.ok
        ? QStringLiteral("열기를 취소했습니다. 이전 결과를 유지합니다.")
        : QStringLiteral("열기를 취소했습니다.");
    pushUi();
    return;
  }
  std::shared_ptr<hv::HierarchyResult> res = load_->takeResult();
  if (!res) { return; }
  result_ = std::move(*res);
  applyResult();
}

void HierAppController::adoptSharedResult(const hv::HierarchyResult& r,
                                          const hv::ScanConfig& cfg) {
  cfg_ = cfg;
  result_ = r;
  inputPath_ = QString::fromStdString(r.rootDir);
  inputLabel_ = QDir(inputPath_).dirName();
  hasInput_ = true;
  hasSyntax_ = false;
  savedNote_.clear();
  errorText_.clear();
  cacheSerial_++;
  resetTreeState();
  statusText_ = QStringLiteral("Signal Tracer가 연 같은 폴더를 재파싱 없이 "
                               "재사용했습니다: %1개 인스턴스, 최대 깊이 %2.")
      .arg(static_cast<int>(result_.nodes.size())).arg(result_.maxDepth);
  ui_ = QVariantMap();
  pushUi();
}
