#pragma once
#include <QMap>
#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <memory>
#include "FileWatchGuard.h"
#include "RecentFilesStore.h"
#include "builder/InstanceOptions.h"
#include "generator/DePselDiagram.h"
#include "types/BuildResult.h"
#include "types/RowEdit.h"
#include "verify/VerifyTypes.h"
class TopPipelineRunner;
// Top Builder(3번째 도구)의 QML 컨트롤러. 컨텍스트 이름은 topBuilder.
class TopAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit TopAppController(QObject* parent = nullptr);
  ~TopAppController() override;
  QVariantMap ui() const { return ui_; }
  Q_INVOKABLE void openFolder(const QString& pathOrUrl);
  Q_INVOKABLE void openRecent(const QString& pathOrUrl);
  Q_INVOKABLE void setAutoReload(bool enabled);
  Q_INVOKABLE void setTopName(const QString& name);
  Q_INVOKABLE void rebuild();
  Q_INVOKABLE void startPipeline();
  Q_INVOKABLE void stopPipeline();
  void setPipelineStepDelayForTest(int ms);
  void setSimToolsAvailableForTest(bool available);
  Q_INVOKABLE void duplicateInstance(const QString& fileName);
  Q_INVOKABLE void removeInstance(const QString& fileName);
  Q_INVOKABLE void setInstanceNames(const QString& fileName,
                                    const QString& namesCsv);
  Q_INVOKABLE void setNetAutoNumber(const QString& fileName, bool enabled);
  Q_INVOKABLE void setShareClockReset(const QString& fileName, bool enabled);
  Q_INVOKABLE void saveVerilog(const QString& pathOrUrl);
  Q_INVOKABLE void saveBlockDiagram(const QString& pathOrUrl);
  Q_INVOKABLE void saveStubs(const QString& folderUrl);
  Q_INVOKABLE void saveConstraints(const QString& pathOrUrl);
  Q_INVOKABLE void closeErrors();
  Q_INVOKABLE void openErrors();
  Q_INVOKABLE void copyErrors();
  Q_INVOKABLE void setCheckFilter(const QString& filter);
  Q_INVOKABLE void setRowFields(const QString& file, int row,
                                const QString& net, const QString& type);
  Q_INVOKABLE void resetRowEdit(const QString& file, int row);
  Q_INVOKABLE void discardEdits();
  Q_INVOKABLE void saveEditedExcel();
  Q_INVOKABLE void saveEditedExcelAs(const QString& pathOrUrl);
  Q_INVOKABLE void setVerifyAfterBuild(bool enabled);
  Q_INVOKABLE void verifyNow();
  Q_INVOKABLE void setVerifyFilter(const QString& filter);
  Q_INVOKABLE void saveVerifyReport(const QString& pathOrUrl);
  Q_INVOKABLE void verifyExternalFile(const QString& pathOrUrl);
  Q_INVOKABLE void emitL2Tb(const QString& pathOrUrl);
  Q_INVOKABLE void toggleDiagramModule(const QString& instance);
  Q_INVOKABLE void copyDiagramSvg();
 signals:
  void uiChanged();
 private slots:
  void onWatchedStable(const QString& path);
  void onPipelineChanged();
  void onPipelineFinished(quint64 serial);
 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void loadFolder(const QString& folderPath);
  void applyBuild(const top::BuildResult& res, bool autoVerify = true);
  void applyPipelineOutcome(quint64 serial);
  bool canRegenerate() const;  QString suggestedSaveUrl() const;
  QString suggestedExportUrl(const QString& suffix) const;
  QVariantList filesToVariant() const;
  QVariantList errorsToVariant() const;
  QVariantList warningsToVariant() const;
  void optionChanged(const QString& fileName);  void pruneOptions();
  void pushUi();
  void fillCheckUi(QVariantMap& map) const;
  void rebuildForEdit();
  bool saveEditsFor(const QString& target, bool asCopy);
  void runVerify();  void clearVerify();
  void fillVerifyUi(QVariantMap& map) const;
  void rebuildDiagram();
  void fillDiagramUi(QVariantMap& map) const;
  void writeDiagramSvg();
  top::BuildResult last_;
  toolbox::RecentFilesStore recent_{QStringLiteral("top_builder")};
  toolbox::FileWatchGuard watcher_;
  QMap<QString, top::InstanceOptions> instOpts_;
  top::RowEditMap rowEdits_;
  QString checkFilter_ = QStringLiteral("all");
  QString folderPath_;
  QString topName_ = QStringLiteral("top");
  QString topNameError_;
  QString code_;
  bool hasFolder_ = false;  bool errorDialogOpen_ = false;
  bool autoReload_ = false;  QString statusText_;
  QString errorText_;  QString reloadNote_;
  top::verify::VerifyResult verifyResult_;
  QString verifyFilter_ = QStringLiteral("all");
  QString verifyCode_;  QString verifyName_;
  bool verifyAfterBuild_ = true;
  QVariantMap ui_;
  top::DePselDiagram diagram_;
  QString diagramSvg_;
  QString diagramUrl_;
  QString diagramFile_;
  QString diagramSel_;
  int diagramSerial_ = 0;
  std::unique_ptr<TopPipelineRunner> pipeline_;
};
