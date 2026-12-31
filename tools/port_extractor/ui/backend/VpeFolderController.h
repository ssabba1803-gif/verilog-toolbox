#pragma once
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <vector>
#include "pipeline/FolderBatch.h"
#include "pipeline/FolderTop.h"
#include "VpeFolderPreview.h"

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
  void reloadFolder();  // 새로고침: 수동으로 바꿔 둔 출력 폴더 유지
  Q_INVOKABLE void setItemChecked(int index, bool checked);
  Q_INVOKABLE void selectAll(bool checked);
  Q_INVOKABLE void setOutputDir(const QString& pathOrUrl);
  Q_INVOKABLE void saveBatch();
  Q_INVOKABLE void reset();
  Q_INVOKABLE void setTopChoice(const QString& module);
  Q_INVOKABLE void selectEntry(int index);
  Q_INVOKABLE void copyBlockSvg();

 signals:
  void uiChanged();
  void toastRequested(const QString& text, bool ok);

 private slots:
  void onBatchProgress(int done, int total, const QString& input);
  void onBatchDone();

 private:
  struct Item {
    QString path, relPath, name, ext, reason;
    QString status, statusText;  // ok | warn | fail (일괄 저장 후 표시)
    bool recognized = false, checked = false;
    QString topRole;      // top | matched | unmatched | ""
    QString topBadge;     // 미리보기 배지 문구
    QString outputNames;  // 저장될 파일명 목록
  };
  vpe::ExtractConfig baseConfig() const;
  void clearState();
  void pushUi();
  void openFolderRescan(const QString& pathOrUrl, bool keepOutput);
  void applyScan(const QString& folder);
  QString shortReason(const std::string& code, const std::string& msg,
                      int line) const;
  QString failedLine(const vpe::BatchItemResult& item) const;
  QString warningLine(const vpe::BatchItemResult& item) const;
  QString failedLines(const vpe::BatchResult& res) const;
  QString warningLines(const vpe::BatchResult& res) const;
  void applyItemStatus(Item& it, const vpe::BatchItemResult& r) const;
  void applyBatchStatuses(const vpe::BatchResult& res);
  void applyTopPlan(const QString& wantTop);
  QVariantMap buildPreview(const Item& it);
  void refreshPreviewSelection();

  SettingsStore* settings_ = nullptr;
  QList<Item> items_;
  QString folder_, folderName_, outputDir_, errorText_;
  QString progressText_, summaryText_, failedText_, warningText_;
  QStringList headerDirs_;
  vpe::FolderTopPlan topPlan_;
  QString topChoice_, topAuto_;
  bool busy_ = false, done_ = false;
  int successCount_ = 0, failedCount_ = 0, batchTotal_ = 0;
  BatchWorker* worker_ = nullptr;
  VpeFolderPreviewState pv_;
  QVariantMap ui_;
};
