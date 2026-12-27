#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "FileWatchGuard.h"
#include "RecentFilesStore.h"
#include "types/MemTypes.h"

// 6번째 도구 메모리 래퍼 생성기의 QML 컨트롤러. 컨텍스트 이름은 memWrapper.
class MemAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit MemAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void openRecent(const QString& pathOrUrl);
  Q_INVOKABLE void setAutoReload(bool enabled);
  Q_INVOKABLE void saveTemplate(const QString& pathOrUrl);
  Q_INVOKABLE void saveAll(const QString& pathOrUrl);
  Q_INVOKABLE void convertInit(const QString& pathOrUrl);

 signals:
  void uiChanged();

 private slots:
  void onWatchedFileStable(const QString& path);

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  QString templateSuggestedUrl() const;
  QString convertErrorText(const QString& path, const QString& err) const;
  QVariantList portsToVariant() const;
  void loadFile(const QString& path);
  void applyResult(const mem::MemResult& res);
  void failSettings(const QString& where, const QString& cause,
                    const QString& action);
  bool writeText(const QString& path, const QString& text);
  void pushUi();

  mem::MemResult last_;
  toolbox::RecentFilesStore recent_{QStringLiteral("mem_wrapper")};
  toolbox::FileWatchGuard watcher_;
  QString inputPath_;
  QString fileName_;
  QString statusText_;
  QString errorText_;
  QString reloadNote_;
  QString suggestedUrl_;
  QString savedPath_;
  QString lastConvertPath_;
  bool hasFile_ = false;
  bool codeReady_ = false;
  bool autoReload_ = true;
  QVariantMap ui_;
};
