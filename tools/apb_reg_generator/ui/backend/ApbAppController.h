#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "backend/ErrorListModel.h"
#include "backend/PreviewTableModel.h"
#include "types/MapDocument.h"
#include "types/ValidationResult.h"

class ApbAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QObject* previewModel READ previewModel CONSTANT)
  Q_PROPERTY(QObject* errorModel READ errorModel CONSTANT)
 public:
  explicit ApbAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }
  QObject* previewModel() const;
  QObject* errorModel() const;

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void downloadTemplate(const QString& pathOrUrl);
  Q_INVOKABLE void setModuleName(const QString& name);
  Q_INVOKABLE bool runValidation();
  Q_INVOKABLE bool generateRtl();
  Q_INVOKABLE void saveVerilog(const QString& pathOrUrl);
  Q_INVOKABLE void saveCHeader(const QString& pathOrUrl);
  Q_INVOKABLE void saveSpecDoc(const QString& pathOrUrl);
  Q_INVOKABLE void setSimEnabled(bool enabled);
  Q_INVOKABLE void runSimCheck();
  Q_INVOKABLE void closeSimDialog();
  Q_INVOKABLE void copySimLog();
  Q_INVOKABLE void loadWorkspace(const QString& excelPath,
                                 const QString& moduleName, bool simEnabled);
  Q_INVOKABLE void closeErrors();
  Q_INVOKABLE void copyErrors();

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  QString suggestedBaseUrl(const QString& suffix) const;
  bool writeTextSafely(const QString& path, const QString& text,
                       const QString& what);
  void refreshPreview();
  void pushUi();

  PreviewTableModel* preview_ = nullptr;
  ErrorListModel* errors_ = nullptr;
  apb::MapDocument doc_;
  apb::ValidationResult lastResult_;
  QString moduleName_ = QStringLiteral("apb_reg_map");
  QString moduleError_;
  QString fileName_;
  QString excelPath_;
  QString statusText_;
  QString errorText_;
  QString codeText_;
  bool validationOk_ = false;
  bool codeReady_ = false;
  bool errorDialogOpen_ = false;
  bool simEnabled_ = false;  // 시뮬레이션 검증 토글: 기본 OFF
  bool simDialogOpen_ = false;
  bool simPass_ = false;
  bool simMissing_ = false;
  QString simTitle_;
  QString simLog_;
  QVariantMap ui_;
};
