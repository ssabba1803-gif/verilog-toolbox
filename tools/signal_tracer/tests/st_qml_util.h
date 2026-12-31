#pragma once
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QTest>

// Signal Tracer QML 버튼 검증용 헤드리스(offscreen) 도우미.
namespace sttest {

// 테스트 프로세스에 하나만 두는 헤드리스 GUI 앱.
inline void ensureGuiApp() {
  static int argc = 1;
  static char name[] = "st_tests";
  static char* argv[] = {name, nullptr};
  static QGuiApplication* app = nullptr;
  if (app != nullptr) { return; }
  qputenv("QT_QPA_PLATFORM", "offscreen");
  qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
  app = new QGuiApplication(argc, argv);
}

inline QQuickItem* byName(QQuickItem* root, const QString& name) {
  if (root->objectName() == name) { return root; }
  for (QQuickItem* c : root->childItems()) {
    QQuickItem* hit = byName(c, name);
    if (hit != nullptr) { return hit; }
  }
  return nullptr;
}

inline void clickItem(QQuickWindow* win, QQuickItem* item) {
  const QPointF c =
      item->mapToScene(QPointF(item->width() / 2, item->height() / 2));
  QTest::mouseClick(win, Qt::LeftButton, Qt::NoModifier, c.toPoint());
  QTest::qWait(120);
}

}  // namespace sttest
