#pragma once
#include <QObject>
#include <QString>
#include <QThreadPool>
#include <QVariantList>
#include <QVariantMap>
#include <atomic>
#include <memory>
#include "FileWatchGuard.h"
#include "RecentFilesStore.h"
#include "backend/ErrorListModel.h"
#include "backend/PreviewTableModel.h"
#include "sim/SimRunner.h"
#include "types/MapDocument.h"
#include "types/ValidationResult.h"

class SimWorkerTask;

class ApbAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QObject* previewModel READ previewModel CONSTANT)
  Q_PROPERTY(QObject* errorModel READ errorModel CONSTANT)
 public:
  explicit ApbAppController(QObject* parent = nullptr);
  ~ApbAppController() override;
  QVariantMap ui() const { return ui_; }
  QObject* previewModel() const;
  QObject* errorModel() const;

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void openRecent(const QString& pathOrUrl);
  Q_INVOKABLE void setAutoReload(bool enabled);
  Q_INVOKABLE void downloadTemplate(const QString& pathOrUrl);
  Q_INVOKABLE void setModuleName(const QString& name);
  Q_INVOKABLE bool runValidation();
  Q_INVOKABLE bool generateRtl();
  Q_INVOKABLE void saveVerilog(const QString& pathOrUrl);
  Q_INVOKABLE void saveCHeader(const QString& pathOrUrl);
  Q_INVOKABLE void saveSpecDoc(const QString& pathOrUrl);
  Q_INVOKABLE void setSimEnabled(bool enabled);
  Q_INVOKABLE void runSimCheck();
  Q_INVOKABLE void cancelSimCheck();
  Q_INVOKABLE void closeSimDialog();
  Q_INVOKABLE void copySimLog();
  Q_INVOKABLE void closeErrors();
  Q_INVOKABLE void copyErrors();

 signals:
  void uiChanged();

 private slots:
  void onWatchedFileStable(const QString& path);

 private:
  friend class SimWorkerTask;
  void onSimFinished(quint64 serial, const apb::sim::SimRunResult& res);
  QString normalizePath(const QString& pathOrUrl) const;
  QString suggestedBaseUrl(const QString& suffix) const;
  bool writeTextSafely(const QString& path, const QString& text,
                       const QString& what);
  void refreshPreview();
  void pushUi();
  void reloadFromWatch();

  PreviewTableModel* preview_ = nullptr;
  ErrorListModel* errors_ = nullptr;
  toolbox::RecentFilesStore recent_{QStringLiteral("apb_reg_generator")};
  toolbox::FileWatchGuard watcher_;
  apb::MapDocument doc_;
  apb::ValidationResult lastResult_;
  QString moduleName_ = QStringLiteral("apb_reg_map");
  QString moduleError_;
  QString fileName_;
  QString excelPath_;
  QString statusText_;
  QString errorText_;
  QString reloadNote_;
  QString codeText_;
  bool validationOk_ = false;
  bool codeReady_ = false;
  bool errorDialogOpen_ = false;
  bool simEnabled_ = false;  // 시뮬레이션 검증 토글: 기본 OFF
  bool simDialogOpen_ = false;
  bool simPass_ = false;
  bool simMissing_ = false;
  bool autoReload_ = true;   // 엑셀 외부 저장 시 자동 다시 읽기 기본 ON
  QString simTitle_;
  QString simLog_;
  bool simRunning_ = false;
  quint64 simSerial_ = 0;
  QThreadPool simPool_;
  std::shared_ptr<std::atomic<bool>> simCancel_;
  QVariantMap ui_;
};
