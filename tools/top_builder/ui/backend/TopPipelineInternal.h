#pragma once
#include <QPointer>
#include <QRunnable>
#include <atomic>
#include <memory>
#include "SimTools.h"
#include "TopPipeline.h"

// 워커 스레드에서 도는 1회분 문맥(스레드 로컬).
struct TopPipelineCtx {
  // 러너가 먼저 파괴되면 비워진다(콜백 직전 null 검사).
  QPointer<TopPipelineRunner> guard;
  quint64 serial = 0;
  TopPipelineInput input;
  std::shared_ptr<std::atomic<bool>> cancel;
  std::shared_ptr<TopPipelineOutcome> out;
  toolbox::SimTools tools;
  int delayMs = 0;
  int currentStep = -1;
};

namespace toppipe {

bool isCancelled(const TopPipelineCtx& c);
void startStep(TopPipelineCtx& c, int index);
void doneStep(TopPipelineCtx& c, int index, const QString& status,
              const QString& detail);
// delayMs만큼 10ms씩 나눠 대기하다 취소되면 true.
bool sleepCancelled(const TopPipelineCtx& c);
void skipRemaining(TopPipelineCtx& c, int from, const QString& detail);
// 2단계 순차 실행(예외는 호출자 run()이 잡는다).
void runSteps(TopPipelineCtx& c);
void failFromException(TopPipelineCtx& c, const QString& msg);

// ① 엑셀 다시 읽기(병렬 파싱) + ② Top Verilog 생성.
bool stepLoadExcel(TopPipelineCtx& c);

}  // namespace toppipe

// QThreadPool에서 파이프라인 1회분(①~②)을 순서대로 실행하는 작업.
class TopPipelineTask : public QRunnable {
 public:
  TopPipelineTask(TopPipelineRunner* runner, quint64 serial,
                  const TopPipelineInput& input,
                  std::shared_ptr<std::atomic<bool>> cancel,
                  std::shared_ptr<TopPipelineOutcome> out,
                  const toolbox::SimTools& tools, int delayMs);
  void run() override;
 private:
  QPointer<TopPipelineRunner> guard_;
  quint64 serial_;
  TopPipelineInput input_;
  std::shared_ptr<std::atomic<bool>> cancel_;
  std::shared_ptr<TopPipelineOutcome> out_;
  toolbox::SimTools tools_;
  int delayMs_;
};
