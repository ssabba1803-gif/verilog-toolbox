#pragma once
#include <QList>
#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include "FileWatchGuard.h"
#include "../../core/pipeline/ExtractPipeline.h"
#include "PreviewModel.h"
#include "SettingsStore.h"
#include "VpeBlockPreview.h"
#include "VpeTopLinkUi.h"
class VpeFolderController;
class Worker;

class VpeAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QVariantList steps READ steps NOTIFY stepsChanged)
  Q_PROPERTY(QObject* portsModel READ portsModel CONSTANT)
  Q_PROPERTY(QObject* folder READ folder CONSTANT)
 public:
  explicit VpeAppController(QObject* parent = nullptr);
  ~VpeAppController() override;
  QVariantMap ui() const;
  QVariantList steps() const { return steps_; }
  QObject* portsModel() const; QObject* folder() const;
  Q_INVOKABLE void startPath(const QString& path);
  Q_INVOKABLE void setAutoReload(bool enabled);
  Q_INVOKABLE void chooseModule(const QString& name);
  Q_INVOKABLE void saveNow();
  Q_INVOKABLE void recompute();
  Q_INVOKABLE void reset();
  Q_INVOKABLE void showModule(int index);
  Q_INVOKABLE void searchPorts(const QString& text);
  Q_INVOKABLE void selectRows(const QVariantList& rows);
  Q_INVOKABLE void copyRows(bool includeHeader);
  Q_INVOKABLE void copyBlockSvg();
  Q_INVOKABLE void focusPort(int visibleRow);
  Q_INVOKABLE QVariantMap checkSnippet(int visibleRow) const;
  Q_INVOKABLE QVariantMap checkSnippetForPort(int portIndex) const;
  Q_INVOKABLE void openPath(const QString& kind);
  Q_INVOKABLE void setOption(const QString& key, const QVariant& value);
  Q_INVOKABLE void chooseTopInstance(int index);
  Q_INVOKABLE void setSaveDir(const QString& path);
  Q_INVOKABLE void resetSaveDir();
 signals:
  void uiChanged();
  void stepsChanged();
 private slots:
  void onStep(int index, const QString& state);
  void onWorkerDone();
  void onWatchedStable(const QString& path);
 private:
  vpe::ExtractConfig buildConfig(const QString& path) const;
  void startWorker(const QString& path, const vpe::ExtractConfig& cfg);
  void applyResult();
  void updateBlock();
  void openModuleChoice();
  QString buildErrorText(); QString buildWarningText();
  void pushUi(); void resetSteps();
  void addSaveUi(QVariantMap& m) const;
  void appendLog(const QString& line);
  void setStep(int index, const QString& state);
  void notifyReloadDone();
  void resetAutoTop();
  bool advanceAutoTop();
  SettingsStore settings_;
  VpeFolderController* folder_ = nullptr;
  toolbox::FileWatchGuard watcher_;
  PreviewModel* preview_ = nullptr;
  Worker* worker_ = nullptr;
  vpe::ExtractResult result_;
  vpe::ExtractConfig config_;
  QString screen_ = "drop", statusText_, errorText_, warningText_;
  QString warningDetails_;
  QString logText_, moduleLabel_, copyNote_;
  QString excelPath_, folderPath_, inputPath_; QString saveDir_;
  QString definesText_, paramsText_;
  QStringList candidates_, moduleNames_, logLines_;
  QList<int> selectedRows_;
  QVariantList steps_;
  bool busy_ = false, canSave_ = false, moduleChoiceOpen_ = false;
  bool autoReload_ = true, pendingReloadNote_ = false;
  QString reloadNote_;
  int currentModule_ = 0, progressPercent_ = 0;
  bool autoTopDone_ = false, autoTopTried_ = false;
  int autoTopIndex_ = -1;
  QStringList autoTopCandidates_;
  VpeTopLinkUi top_;
  VpeBlockPreview block_;
};
