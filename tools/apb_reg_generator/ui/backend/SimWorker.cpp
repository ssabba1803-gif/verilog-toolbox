#include "backend/SimWorker.h"
#include <QMetaObject>
#include <exception>
#include <utility>
#include "backend/ApbAppController.h"
#include "sim/SimRunner.h"

SimWorkerTask::SimWorkerTask(ApbAppController* owner, quint64 serial,
                             const apb::RtlDesign& design,
                             const QString& moduleName,
                             std::shared_ptr<std::atomic<bool>> cancel,
                             int timeoutMs)
    : owner_(owner), serial_(serial), design_(design),
      moduleName_(moduleName), cancel_(std::move(cancel)),
      timeoutMs_(timeoutMs) {}

void SimWorkerTask::run() {
  apb::sim::SimRunResult res;
  try {
    res = apb::sim::runLocalSimulation(
        design_, moduleName_, timeoutMs_, cancel_.get());
  } catch (const std::exception& e) {
    res = apb::sim::SimRunResult();
    res.title = QStringLiteral("시뮬레이션 오류");
    res.log = QStringLiteral("내부 오류: ") + QString::fromUtf8(e.what());
  } catch (...) {
    res = apb::sim::SimRunResult();
    res.title = QStringLiteral("시뮬레이션 오류");
    res.log = QStringLiteral("알 수 없는 내부 오류가 발생했습니다.");
  }
  if (owner_.isNull()) { return; }
  QMetaObject::invokeMethod(owner_.data(),
      [guard = owner_, serial = serial_, res]() {
        if (guard) { guard->onSimFinished(serial, res); }
      }, Qt::QueuedConnection);
}
