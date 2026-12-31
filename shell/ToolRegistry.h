#pragma once
#include <QHash>
#include <QObject>
#include <QSettings>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>

// 도구 목록(id, title, qmlUrl, sidebar).
// 새 도구 추가 시 ToolSetup.cpp에서 add() 한 줄만 더 부르면 된다.
// sidebar=false 도구는 사이드바 최상위에 안 보이고 다른 도구 화면에서 연다.
// 사용자가 바꾼 사이드바 순서는 QSettings(sidebar/order)에 자동 저장된다.
class ToolRegistry : public QObject {
  Q_OBJECT
  // tools: ToolHost가 띄우는 모든 화면(숨은 하위 화면 포함).
  Q_PROPERTY(QVariantList tools READ tools NOTIFY toolsChanged)
  Q_PROPERTY(QVariantList sidebarTools READ sidebarTools NOTIFY toolsChanged)
  Q_PROPERTY(bool customOrder READ customOrder NOTIFY toolsChanged)
 public:
  explicit ToolRegistry(QObject* parent = nullptr);
  explicit ToolRegistry(QSettings* settings, QObject* parent = nullptr);
  ~ToolRegistry() override;
  QVariantList tools() const;
  QVariantList sidebarTools() const;
  bool customOrder() const { return order_ != defaultIds_; }
  void add(const QString& id, const QString& title, const QString& qmlUrl,
           bool sidebar = true);
  Q_INVOKABLE void moveUp(int index);
  Q_INVOKABLE void moveDown(int index);
  Q_INVOKABLE void resetOrder();
  // 저장된 순서와 기본 목록을 안전하게 병합한다(모르는 ID 무시, 새 도구 뒤에).
  static QStringList mergeOrder(const QStringList& defaults,
                                const QStringList& saved);

 signals:
  void toolsChanged();

 private:
  void rebuild();
  void saveOrder();

  QHash<QString, QVariantMap> byId_;
  QStringList defaultIds_;
  QStringList hiddenIds_;
  QStringList order_;
  QSettings* settings_ = nullptr;
  bool ownedSettings_ = false;
};
