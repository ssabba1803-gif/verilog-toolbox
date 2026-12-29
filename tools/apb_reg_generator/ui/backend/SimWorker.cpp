#include "backend/SimWorker.h"
#include <QMetaObject>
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
  const apb::sim::SimRunResult res = apb::sim::runLocalSimulation(
      design_, moduleName_, timeoutMs_, cancel_.get());
  QMetaObject::invokeMethod(owner_, [owner = owner_, serial = serial_, res]() {
    owner->onSimFinished(serial, res);
  }, Qt::QueuedConnection);
}
