#pragma once
#include <QObject>
#include <QString>
#include <atomic>
#include <functional>
#include <memory>
#include "types/ProgressTypes.h"
#include "types/ResultTypes.h"
#include "types/ScanConfig.h"

namespace hierui {

// hv::extractHierarchy(스캔·slang 파싱·연결 인덱스)를 워커 스레드에서 돌린다.
// 진행 이벤트와 결과는 메인 스레드 이벤트 루프로 큐 전달된다.
class HierLoader : public QObject {
  Q_OBJECT
 public:
  // 추출이 끝난 뒤 같은 워커 스레드에서 부를 후처리(그래프 변환 등).
  using PostFn = std::function<void(const hv::HierarchyResult&,
                                    const hv::ProgressCallback&)>;
  explicit HierLoader(QObject* parent = nullptr);
  ~HierLoader() override;
  bool busy() const { return busy_; }
  void start(const hv::ScanConfig& cfg, PostFn post = PostFn());
  void cancel();

  // 워커 스레드가 큐 이벤트로 불러 준다(메인 스레드에서 실행).
  void deliverProgress(quint64 id, const hv::LoadProgress& p);
  void deliverFinished(quint64 id,
                       std::shared_ptr<hv::HierarchyResult> result);

 signals:
  void progressed(const hv::LoadProgress& p);
  void finished(std::shared_ptr<hv::HierarchyResult> result);

 private:
  std::shared_ptr<std::atomic_bool> cancelFlag_;
  quint64 serial_ = 0;
  bool busy_ = false;
};

}  // namespace hierui
