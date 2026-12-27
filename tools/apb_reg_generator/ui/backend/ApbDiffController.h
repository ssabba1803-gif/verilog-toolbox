#pragma once
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>

class ApbAppController;

// APB 페이지 [맵 비교] 다이얼로그 컨트롤러. 컨텍스트 이름은 apbDiffer.
class ApbDiffController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit ApbDiffController(ApbAppController* apb, QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openDiff();
  Q_INVOKABLE void setOldFile(const QString& pathOrUrl);
  Q_INVOKABLE void setNewFile(const QString& pathOrUrl);
  Q_INVOKABLE void runDiff();
  Q_INVOKABLE void closeDiff();
  Q_INVOKABLE void copySummary();

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void pushUi();

  ApbAppController* apb_ = nullptr;
  QString oldPath_;
  QString newPath_;
  QString statusText_;
  QString errorText_;
  QString summaryText_;
  QVariantList entries_;
  QStringList headerLines_;
  bool open_ = false;
  bool hasResult_ = false;
  bool headerImpact_ = false;
  QVariantMap ui_;
};
