#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "types/StubTypes.h"

// 4번째 도구 Stub Gen의 QML 컨트롤러. 컨텍스트 이름은 stubGen.
class StubAppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  explicit StubAppController(QObject* parent = nullptr);
  ~StubAppController() override = default;
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void openFile(const QString& pathOrUrl);
  Q_INVOKABLE void run();
  Q_INVOKABLE void saveStub(const QString& pathOrUrl);
  Q_INVOKABLE void setClockName(const QString& name);
  Q_INVOKABLE void setResetName(const QString& name);
  Q_INVOKABLE void setOutputMode(const QString& port, const QString& mode);
  Q_INVOKABLE void setOutputInput(const QString& port,
                                  const QString& input);

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void loadDesign(const QString& path, const QString& text);
  void regenerate();
  bool writeStub(const QString& path, const QString& verb);
  void pushUi();
  void notifyToast(const QString& text, bool ok = true);
  QString stubPathForInput() const;
  bool isInputPort(const QString& name) const;
  stub::OutputSetting* settingOf(const QString& port);

  stub::StubDesign design_;
  QString inputPath_;
  QString fileName_;
  QString statusText_;
  QString errorText_;
  QString savedPath_;
  QString code_;
  QString clock_;
  QString reset_;
  bool resetActiveLow_ = true;
  bool hasFile_ = false;
  QString toastText_;
  int toastSerial_ = 0;
  bool toastOk_ = true;
  QVariantMap ui_;
};
