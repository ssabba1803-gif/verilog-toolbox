#include "backend/HierWorker.h"
#include <QMetaObject>
#include "api/HierarchyExtractor.h"

namespace hierui {
namespace {

hv::ProgressCallback makeReporter(QPointer<HierLoader> guard,
                                  std::shared_ptr<std::atomic_bool> flag,
                                  quint64 id) {
  return [guard, flag, id](const hv::LoadProgress& p) {
    if (flag->load() || guard.isNull()) { return; }
    QMetaObject::invokeMethod(guard.data(), [guard, id, p]() {
      if (guard) { guard->deliverProgress(id, p); }
    }, Qt::QueuedConnection);
  };
}

}  // namespace

void runLoadWorker(QPointer<HierLoader> guard, const hv::ScanConfig& cfg,
                   std::shared_ptr<std::atomic_bool> flag, quint64 id,
                   HierLoader::PostFn post) {
  hv::ExtractCallbacks cb;
  cb.isCancelled = [flag]() { return flag->load(); };
  const hv::ProgressCallback report = makeReporter(guard, flag, id);
  cb.onProgress = report;
  auto res = std::make_shared<hv::HierarchyResult>(
      hv::extractHierarchy(cfg, cb));
  if (flag->load()) { res->cancelled = true; }
  if (post && !res->cancelled) { post(*res, report); }
  if (flag->load()) { res->cancelled = true; }
  if (guard.isNull()) { return; }
  QMetaObject::invokeMethod(guard.data(), [guard, id, res]() {
    if (guard) { guard->deliverFinished(id, res); }
  }, Qt::QueuedConnection);
}

}  // namespace hierui
