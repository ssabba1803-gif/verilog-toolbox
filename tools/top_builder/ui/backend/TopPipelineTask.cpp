#include <QThread>
#include "backend/TopPipelineInternal.h"

namespace toppipe {

bool isCancelled(const TopPipelineCtx& c) {
  return c.cancel != nullptr && c.cancel->load();
}

void startStep(const TopPipelineCtx& c, int index) {
  c.runner->stepStarted(c.serial, index);
}

void doneStep(TopPipelineCtx& c, int index, const QString& status,
              const QString& detail) {
  c.runner->stepDone(c.serial, index, status, detail);
}

bool sleepCancelled(const TopPipelineCtx& c) {
  if (c.delayMs <= 0) { return isCancelled(c); }
  int waited = 0;
  while (waited < c.delayMs) {
    if (isCancelled(c)) { return true; }
    QThread::msleep(10);
    waited += 10;
  }
  return isCancelled(c);
}

void skipRemaining(TopPipelineCtx& c, int from, const QString& detail) {
  for (int i = from; i < 5; ++i) {
    doneStep(c, i, QStringLiteral("SKIP"), detail);
  }
}

}  // namespace toppipe

TopPipelineTask::TopPipelineTask(TopPipelineRunner* runner, quint64 serial,
                                 const TopPipelineInput& input,
                                 std::shared_ptr<std::atomic<bool>> cancel,
                                 std::shared_ptr<TopPipelineOutcome> out,
                                 const toolbox::SimTools& tools, int delayMs)
    : runner_(runner), serial_(serial), input_(input), cancel_(cancel),
      out_(out), tools_(tools), delayMs_(delayMs) {}

void TopPipelineTask::run() {
  TopPipelineCtx c;
  c.runner = runner_;
  c.serial = serial_;
  c.input = input_;
  c.cancel = cancel_;
  c.out = out_;
  c.tools = tools_;
  c.delayMs = delayMs_;
  bool cancelled = !toppipe::stepLoadExcel(c);
  const bool built = c.out->buildOk;
  if (!cancelled && built) { cancelled = !toppipe::stepL1(c); }
  if (!cancelled && built) { cancelled = !toppipe::stepL2(c); }
  if (!cancelled && built) { cancelled = !toppipe::stepExternal(c); }
  if (cancelled) { c.out->cancelled = true; }
  runner_->workerFinished(serial_);
}
