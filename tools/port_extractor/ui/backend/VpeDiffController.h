#pragma once
#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include "exporter/PortDiff.h"

class PortDiffWorker;

// Port Extractor 의 [버전 비교] 대화상자 컨트롤러. 컨텍스트 이름은 portDiffer.
class VpeDiffController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit VpeDiffController(QObject* parent = nullptr);
  ~VpeDiffController() override;
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openDiff();
  Q_INVOKABLE void closeDiff();
  Q_INVOKABLE void setDiffOldFile(const QString& pathOrUrl);
  Q_INVOKABLE void setDiffNewFile(const QString& pathOrUrl);
  Q_INVOKABLE void runDiff();
  Q_INVOKABLE void copyDiff();

 signals:
  void uiChanged();

 private slots:
  void onDiffDone();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void applyResult();
  void pushUi();

  PortDiffWorker* worker_ = nullptr;
  vpe::PortDiffResult result_;
  QString oldPath_;
  QString newPath_;
  QString oldLabel_;
  QString newLabel_;
  QString errorText_;
  QString summaryText_;
  QString copyNote_;
  QVariantList rows_;
  bool open_ = false;
  bool busy_ = false;
  bool done_ = false;
  QVariantMap ui_;
};
