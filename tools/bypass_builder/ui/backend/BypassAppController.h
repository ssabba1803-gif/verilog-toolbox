#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "FileWatchGuard.h"
#include "RecentFilesStore.h"
#include "types/BypassTypes.h"

// 5번째 도구 바이패스 모듈 빌더의 QML 컨트롤러. 컨텍스트 이름은 bypassBuilder.
class BypassAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit BypassAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void openRecent(const QString& pathOrUrl);
  Q_INVOKABLE void setAutoReload(bool enabled);
  Q_INVOKABLE void saveVerilog(const QString& pathOrUrl);
  Q_INVOKABLE void saveTemplate(const QString& pathOrUrl);

 signals:
  void uiChanged();

 private slots:
  void onWatchedFileStable(const QString& path);

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void loadFile(const QString& path);
  void applyResult(const bypass::BypassResult& res);
  QVariantList rulesToVariant() const;
  QString templateSuggestedUrl() const;
  void pushUi();

  bypass::BypassResult last_;
  toolbox::RecentFilesStore recent_{QStringLiteral("bypass_builder")};
  toolbox::FileWatchGuard watcher_;
  QString inputPath_;
  QString fileName_;
  QString statusText_;
  QString errorText_;
  QString reloadNote_;
  QString suggestedUrl_;
  QString savedPath_;
  bool hasFile_ = false;
  bool codeReady_ = false;
  bool autoReload_ = true;
  QVariantMap ui_;
};
