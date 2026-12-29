#pragma once
#include <QPointer>
#include <QRunnable>
#include <QString>
#include <atomic>
#include <memory>
#include "types/RtlDesign.h"

class ApbAppController;

// QThreadPool에서 apb_reg 시뮬레이션 검증 1회분을 실행하는 작업.
// 완료되면 큐 시그널로 메인 스레드(컨트롤러)에 결과를 돌려준다.
class SimWorkerTask : public QRunnable {
 public:
  SimWorkerTask(ApbAppController* owner, quint64 serial,
                const apb::RtlDesign& design, const QString& moduleName,
                std::shared_ptr<std::atomic<bool>> cancel, int timeoutMs);
  void run() override;
 private:
  QPointer<ApbAppController> owner_;
  quint64 serial_;
  apb::RtlDesign design_;
  QString moduleName_;
  std::shared_ptr<std::atomic<bool>> cancel_;
  int timeoutMs_;
};
