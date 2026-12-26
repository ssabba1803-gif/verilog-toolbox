#pragma once
#include <QObject>
#include <QString>
#include <QVariantList>

// 사이드바에 보여 줄 도구 목록(id, title, subtitle, qmlUrl).
// 새 도구 추가 시 main.cpp에서 add() 한 줄만 더 부르면 된다.
class ToolRegistry : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantList tools READ tools NOTIFY toolsChanged)
 public:
  explicit ToolRegistry(QObject* parent = nullptr);
  QVariantList tools() const { return tools_; }
  void add(const QString& id, const QString& title,
           const QString& subtitle, const QString& qmlUrl);

 signals:
  void toolsChanged();

 private:
  QVariantList tools_;
};
