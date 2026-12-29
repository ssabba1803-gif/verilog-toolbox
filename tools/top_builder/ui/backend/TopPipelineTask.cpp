#include <QThread>
#include <exception>
#include "backend/TopPipelineInternal.h"

namespace toppipe {

bool isCancelled(const TopPipelineCtx& c) {
  return c.cancel != nullptr && c.cancel->load();
}

void startStep(TopPipelineCtx& c, int index) {
  c.currentStep = index;
  if (c.guard.isNull()) { return; }
  c.guard->stepStarted(c.serial, index);
}

void doneStep(TopPipelineCtx& c, int index, const QString& status,
              const QString& detail) {
  if (c.guard.isNull()) { return; }
  c.guard->stepDone(c.serial, index, status, detail);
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

void runSteps(TopPipelineCtx& c) {
  bool cancelled = !stepLoadExcel(c);
  const bool built = c.out->buildOk;
  if (!cancelled && built) { cancelled = !stepL1(c); }
  if (!cancelled && built) { cancelled = !stepL2(c); }
  if (!cancelled && built) { cancelled = !stepExternal(c); }
  if (cancelled) { c.out->cancelled = true; }
}

// 예외가 난 현재 단계는 FAIL, 남은 단계는 SKIP으로 표시한다.
void failFromException(TopPipelineCtx& c, const QString& msg) {
  const int at = c.currentStep < 0 ? 0 : c.currentStep;
  for (int i = at; i < 5; ++i) {
    const bool cur = i == at;
    doneStep(c, i, cur ? QStringLiteral("FAIL") : QStringLiteral("SKIP"),
             cur ? QStringLiteral("내부 오류: ") + msg
                 : QStringLiteral("이전 단계 오류"));
  }
  c.out->buildOk = false;
}

}  // namespace toppipe

TopPipelineTask::TopPipelineTask(TopPipelineRunner* runner, quint64 serial,
                                 const TopPipelineInput& input,
                                 std::shared_ptr<std::atomic<bool>> cancel,
                                 std::shared_ptr<TopPipelineOutcome> out,
                                 const toolbox::SimTools& tools, int delayMs)
    : guard_(runner), serial_(serial), input_(input), cancel_(cancel),
      out_(out), tools_(tools), delayMs_(delayMs) {}

void TopPipelineTask::run() {
  TopPipelineCtx c;
  c.guard = guard_;
  c.serial = serial_;
  c.input = input_;
  c.cancel = cancel_;
  c.out = out_;
  c.tools = tools_;
  c.delayMs = delayMs_;
  try {
    toppipe::runSteps(c);
  } catch (const std::exception& e) {
    toppipe::failFromException(c, QString::fromUtf8(e.what()));
  } catch (...) {
    toppipe::failFromException(c, QStringLiteral("알 수 없는 내부 오류"));
  }
  if (!guard_.isNull()) { guard_->workerFinished(serial_); }
}
