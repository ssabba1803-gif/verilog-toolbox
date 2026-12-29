#pragma once
#include <QMap>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QThreadPool>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>
#include <atomic>
#include <memory>
#include "SimTools.h"
#include "builder/InstanceOptions.h"
#include "types/BuildResult.h"
#include "types/RowEdit.h"
#include "verify/L2Verify.h"
#include "verify/VerifyTypes.h"

// 파이프라인 단계 수(①~⑤).
inline constexpr int kTopPipelineStepCount = 5;

// ▶ 실행 1회분 입력: 현재 경로와 편집 상태 스냅샷.
struct TopPipelineInput {
  QString folderPath;
  QString topName;
  QMap<QString, top::InstanceOptions> opts;
  top::RowEditMap edits;
};

// 워커 스레드가 만든 결과 묶음(완료 후 메인 스레드가 읽는다).
struct TopPipelineOutcome {
  quint64 serial = 0;
  bool cancelled = false;
  bool buildOk = false;  // ② Top 코드까지 생성 성공
  QString folderPath;
  top::BuildResult build;
  bool l1Ran = false;
  top::verify::VerifyResult l1;
  bool l2Ran = false;
  top::verify::L2Result l2;
  bool externalRan = false;
  top::verify::VerifyResult external;
  QString externalName;
  QString externalFile;
  int fileCount = 0;
  int threadCount = 1;
};

class TopPipelineTask;

// 5단계 자동 파이프라인 ①~⑤의 상태·로그를 보관하고 QThreadPool로 실행한다.
// 상태는 메인 스레드에서만 바뀐다(워커는 시그널만 큐로 보낸다).
class TopPipelineRunner : public QObject {
  Q_OBJECT
 public:
  explicit TopPipelineRunner(QObject* parent = nullptr);
  ~TopPipelineRunner() override;
  void start(const TopPipelineInput& input);
  void stop();
  void shutdown();
  void resetToIdle();
  bool active() const { return active_; }
  bool cancelRequested() const { return cancelRequested_; }
  quint64 serial() const { return serial_; }
  void setStepDelayMs(int ms) { stepDelayMs_ = ms; }
  void setToolsOverride(const toolbox::SimTools& tools, bool enabled);
  std::shared_ptr<TopPipelineOutcome> outcome() const { return outcome_; }
  QString overall() const { return overall_; }
  QString summaryLine() const { return summary_; }
  QVariantMap toVariantMap() const;
 signals:
  void changed();
  void finished(quint64 serial);
  void stepStarted(quint64 serial, int index);
  void stepDone(quint64 serial, int index, const QString& status,
                const QString& detail);
  void logLine(quint64 serial, const QString& line);
  void workerFinished(quint64 serial);
 private slots:
  void onStepStarted(quint64 serial, int index);
  void onStepDone(quint64 serial, int index, const QString& status,
                  const QString& detail);
  void onLogLine(quint64 serial, const QString& line);
  void onWorkerFinished(quint64 serial);
 private:
  friend class TopPipelineTask;
  void resetSteps();
  void markRemainingCancelled();
  void finishCancelled(quint64 serial);
  void finishDone(quint64 serial);
  QString stepLine(int index, const QString& status,
                   const QString& detail) const;
  QString buildSummary() const;
  QString stateText() const;
  QVariantList stepsToVariant() const;
  QThreadPool pool_;
  std::shared_ptr<std::atomic<bool>> cancel_;
  std::shared_ptr<TopPipelineOutcome> outcome_;
  quint64 serial_ = 0;
  bool active_ = false;
  bool cancelRequested_ = false;
  QString state_ = QStringLiteral("idle");
  QString overall_;
  QString summary_;
  int currentStep_ = -1;
  int stepDelayMs_ = 0;
  bool useToolsOverride_ = false;
  toolbox::SimTools toolsOverride_;
  QVector<QString> labels_;
  QVector<QString> statuses_;
  QVector<QString> details_;
  QStringList log_;
};
