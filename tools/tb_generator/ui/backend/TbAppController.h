#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "FileWatchGuard.h"
#include "RecentFilesStore.h"
#include "types/TbTypes.h"

// 4번째 도구 TB 생성기(테스트벤치 틀 자동 생성)의 QML 컨트롤러.
// 컨텍스트 이름은 tbController.
class TbAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit TbAppController(QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void openRecent(const QString& pathOrUrl);
  Q_INVOKABLE void setAutoReload(bool enabled);
  Q_INVOKABLE void setClockName(const QString& name);
  Q_INVOKABLE void setResetName(const QString& name);
  Q_INVOKABLE void setResetActiveLow(bool activeLow);
  Q_INVOKABLE void saveTestbench(const QString& pathOrUrl);

 signals:
  void uiChanged();

 private slots:
  void onWatchedFileStable(const QString& path);

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void clearDesign();
  void loadDesign(const QString& path, const tb::TbDesign& design);
  void regenerate();
  void pushUi();
  void notifyToast(const QString& text, bool ok = true);

  tb::TbDesign design_;
  toolbox::RecentFilesStore recent_{QStringLiteral("tb_generator")};
  toolbox::FileWatchGuard watcher_;
  QString inputPath_;
  QString fileName_;
  QString statusText_;
  QString errorText_;
  QString reloadNote_;
  QString code_;
  QString savedPath_;
  QString suggestedUrl_;
  QString clockName_;
  QString resetName_;
  QString clockOverride_;
  QString resetOverride_;
  bool resetActiveLow_ = true;
  bool polarityOverride_ = false;
  bool autoReload_ = true;
  bool hasFile_ = false;
  bool codeReady_ = false;
  bool fromExcel_ = false;
  QString toastText_;
  int toastSerial_ = 0;
  bool toastOk_ = true;
  QVariantMap ui_;
};
