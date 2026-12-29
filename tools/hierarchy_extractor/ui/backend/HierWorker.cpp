#include "backend/HierWorker.h"
#include <QMetaObject>
#include <exception>
#include <string>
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

void runExtract(std::shared_ptr<std::atomic_bool> flag,
                const hv::ScanConfig& cfg, HierLoader::PostFn post,
                const hv::ProgressCallback& report, hv::HierarchyResult& out) {
  hv::ExtractCallbacks cb;
  cb.isCancelled = [flag]() { return flag->load(); };
  cb.onProgress = report;
  out = hv::extractHierarchy(cfg, cb);
  if (flag->load()) { out.cancelled = true; }
  if (post && !out.cancelled) { post(out, report); }
  if (flag->load()) { out.cancelled = true; }
}

}  // namespace

void runLoadWorker(QPointer<HierLoader> guard, const hv::ScanConfig& cfg,
                   std::shared_ptr<std::atomic_bool> flag, quint64 id,
                   HierLoader::PostFn post) {
  const hv::ProgressCallback report = makeReporter(guard, flag, id);
  auto res = std::make_shared<hv::HierarchyResult>();
  try {
    runExtract(flag, cfg, post, report, *res);
  } catch (const std::exception& e) {
    res = std::make_shared<hv::HierarchyResult>();
    res->ok = false;
    res->fatalError = std::string("내부 오류: ") + e.what();
  } catch (...) {
    res = std::make_shared<hv::HierarchyResult>();
    res->ok = false;
    res->fatalError = "알 수 없는 내부 오류가 발생했습니다.";
  }
  if (guard.isNull()) { return; }
  QMetaObject::invokeMethod(guard.data(), [guard, id, res]() {
    if (guard) { guard->deliverFinished(id, res); }
  }, Qt::QueuedConnection);
}

}  // namespace hierui
