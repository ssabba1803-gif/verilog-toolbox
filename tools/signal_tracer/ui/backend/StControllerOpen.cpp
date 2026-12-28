#include "backend/StAppController.h"
#include <QDir>
#include "backend/HierLoadBridge.h"

namespace {

bool samePath(const QString& a, const QString& b) {
  return QDir::cleanPath(a).compare(QDir::cleanPath(b),
                                    Qt::CaseInsensitive) == 0;
}

bool cacheMatches(HierAppController* hier, const QString& path) {
  if (hier == nullptr || !hier->hasResult() || hier->isLoading()) {
    return false;
  }
  const QString root = QString::fromStdString(hier->lastResult().rootDir);
  return !root.isEmpty() && samePath(root, path);
}

}  // namespace

void StAppController::openFolder(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  // Hierarchy Extractor가 같은 폴더를 이미 열어 두었으면 그 캐시를 쓴다.
  if (cacheMatches(hier_, path)) {
    useHierarchyCache();
    return;
  }
  hv::ScanConfig cfg;
  cfg.inputs = {path.toStdString()};
  startGraphLoad(cfg, false, path, -1);
}

void StAppController::startGraphLoad(const hv::ScanConfig& cfg, bool fromHier,
                                     const QString& source, int serial) {
  auto sink = std::make_shared<sig::DesignGraph>();
  pendingGraph_ = sink;
  pendingSource_ = source;
  pendingFromHier_ = fromHier;
  pendingSerial_ = serial;
  statusText_ = QStringLiteral("불러오는 중… %1").arg(source);
  pushUi();
  load_->begin(cfg, [sink](const hv::HierarchyResult& r,
                           const hv::ProgressCallback& report) {
    hv::LoadProgress p;
    p.stage = hv::ProgressStage::Index;
    p.detail = "신호 연결 그래프·신호 목록 정리 중";
    p.moduleCount = static_cast<int>(r.moduleDefs.size());
    p.instanceCount = static_cast<int>(r.nodes.size());
    p.signalCount = static_cast<int>(r.connect.nets.size());
    report(p);
    *sink = sig::graphFromHierarchy(r);
  });
}
