#pragma once
#include <QElapsedTimer>
#include <QObject>
#include <QTimer>
#include <QVariantMap>
#include <memory>
#include "backend/HierLoader.h"
#include "backend/LoadUi.h"
#include "types/ScanConfig.h"

namespace hierui {

// 로더 + 진행 표시 상태 + 경과 타이머를 묶어 컨트롤러에 전달한다.
class HierLoadBridge : public QObject {
  Q_OBJECT
 public:
  explicit HierLoadBridge(QObject* parent = nullptr);
  bool busy() const { return loader_.busy(); }
  QVariantMap map() const { return ui_.toMap(); }
  std::shared_ptr<hv::HierarchyResult> takeResult();
  void begin(const hv::ScanConfig& cfg, HierLoader::PostFn post = {});
  void cancel();

 signals:
  void changed();    // 진행 배너/경과 초 갱신
  void finished();   // 정상 종료(성공·실패 모두; takeResult로 확인)
  void cancelled();  // 사용자가 취소

 private:
  void onProgress(const hv::LoadProgress& p);
  void onFinished(std::shared_ptr<hv::HierarchyResult> res);
  void onTick();
  HierLoader loader_;
  LoadUi ui_;
  QTimer tick_;
  QElapsedTimer clock_;
  std::shared_ptr<hv::HierarchyResult> result_;
};

}  // namespace hierui
