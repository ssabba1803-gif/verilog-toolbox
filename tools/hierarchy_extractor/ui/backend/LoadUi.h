#pragma once
#include <QString>
#include <QVariantMap>
#include "types/ProgressTypes.h"

namespace hierui {

// 폴더 로딩 진행 배너(QML ui.load)가 읽는 값. 메인 스레드에서만 갱신한다.
class LoadUi {
 public:
  void begin();
  void applyProgress(const hv::LoadProgress& p);
  void tick(double elapsedMs);
  void finishDone(int files, int modules, double elapsedMs);
  void finishCancelled();
  void finishFailed();
  bool active() const { return active_; }
  QVariantMap toMap() const;

 private:
  QString composeDetail(const hv::LoadProgress& p) const;

  bool active_ = false;
  int stage_ = 0;
  QString detail_;
  double elapsedMs_ = 0.0;
  double fraction_ = 0.0;
  int files_ = 0;
  int sources_ = 0;
  int modules_ = 0;
  int instances_ = 0;
  int signals_ = 0;
  QString doneText_;
  QString state_ = QStringLiteral("idle");
};

}  // namespace hierui
