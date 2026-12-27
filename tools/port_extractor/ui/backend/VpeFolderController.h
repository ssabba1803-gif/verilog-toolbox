#pragma once
#include <QList>
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "pipeline/FolderBatch.h"

class BatchWorker;
class SettingsStore;

// Port Extractor 폴더 일괄 추출 화면(portExtractor.folder)의 컨트롤러.
class VpeFolderController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit VpeFolderController(SettingsStore* settings,
                               QObject* parent = nullptr);
  ~VpeFolderController() override;
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openFolder(const QString& pathOrUrl);
  Q_INVOKABLE void setItemChecked(int index, bool checked);
  Q_INVOKABLE void selectAll(bool checked);
  Q_INVOKABLE void setOutputDir(const QString& pathOrUrl);
  Q_INVOKABLE void saveBatch();
  Q_INVOKABLE void openOutputFolder();
  Q_INVOKABLE void reset();

 signals:
  void uiChanged();

 private slots:
  void onBatchProgress(int done, int total, const QString& input);
  void onBatchDone();

 private:
  struct Item {
    QString path, relPath, name, ext, reason;
    bool recognized = false, checked = false;
  };
  vpe::ExtractConfig baseConfig() const;
  void clearState();
  void pushUi();
  void applyScan(const QString& folder);
  QString failedLine(const vpe::BatchItemResult& item) const;
  QString failedLines(const vpe::BatchResult& res) const;

  SettingsStore* settings_ = nullptr;
  QList<Item> items_;
  QString folder_, folderName_, outputDir_, errorText_;
  QString progressText_, summaryText_, failedText_;
  bool busy_ = false, done_ = false;
  int successCount_ = 0, failedCount_ = 0, batchTotal_ = 0;
  BatchWorker* worker_ = nullptr;
  QVariantMap ui_;
};
