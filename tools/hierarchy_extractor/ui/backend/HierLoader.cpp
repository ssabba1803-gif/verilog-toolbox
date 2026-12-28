#include "backend/HierLoader.h"
#include <QPointer>
#include <QThread>
#include "backend/HierWorker.h"

namespace hierui {

HierLoader::HierLoader(QObject* parent) : QObject(parent) {}

HierLoader::~HierLoader() {
  if (cancelFlag_) { cancelFlag_->store(true); }
}

void HierLoader::start(const hv::ScanConfig& cfg, PostFn post) {
  cancel();  // 이전 작업은 sticky 취소로 끝내고 그 결과를 버린다.
  auto flag = std::make_shared<std::atomic_bool>(false);
  cancelFlag_ = flag;
  busy_ = true;
  const quint64 id = ++serial_;
  QPointer<HierLoader> guard(this);
  QThread* th = QThread::create([guard, cfg, flag, id, post]() {
    runLoadWorker(guard, cfg, flag, id, post);
  });
  connect(th, &QThread::finished, th, &QObject::deleteLater);
  th->start();
}

void HierLoader::cancel() {
  if (cancelFlag_) { cancelFlag_->store(true); }
  cancelFlag_.reset();
  busy_ = false;
  ++serial_;  // 늦게 도착한 이전 작업의 진행/결과 이벤트를 무시한다.
}

void HierLoader::deliverProgress(quint64 id, const hv::LoadProgress& p) {
  if (id != serial_ || !busy_) { return; }
  emit progressed(p);
}

void HierLoader::deliverFinished(quint64 id,
                                 std::shared_ptr<hv::HierarchyResult> res) {
  if (id != serial_) { return; }
  busy_ = false;
  cancelFlag_.reset();
  emit finished(std::move(res));
}

}  // namespace hierui
