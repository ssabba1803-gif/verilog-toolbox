#pragma once
#include <QObject>
#include <QString>
#include <QVariantMap>
#include "WorkspaceState.h"

class VpeAppController;
class ApbAppController;
class TopAppController;

// 여러 도구의 작업 상태(.json)를 저장·복원한다. 컨텍스트 이름은 workspace.
class WorkspaceController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
 public:
  WorkspaceController(VpeAppController* vpe, ApbAppController* apb,
                      TopAppController* top, QObject* parent = nullptr);
  QVariantMap ui() const { return ui_; }

  Q_INVOKABLE void saveWorkspace(const QString& pathOrUrl);
  Q_INVOKABLE void loadWorkspace(const QString& pathOrUrl);

 signals:
  void uiChanged();

 private:
  QString normalizePath(const QString& pathOrUrl) const;
  void setStatus(const QString& text, bool isError);
  void pushUi();

  VpeAppController* vpe_ = nullptr;
  ApbAppController* apb_ = nullptr;
  TopAppController* top_ = nullptr;
  QString statusText_;
  bool statusError_ = false;
  QVariantMap ui_;
};
