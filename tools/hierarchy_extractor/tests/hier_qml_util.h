#pragma once
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QGuiApplication>
#include <QMouseEvent>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QTest>
#include <QWheelEvent>
#include "backend/HierAppController.h"

// Hier Tree QML 탭/스크롤 검증용 헤드리스(offscreen) 도우미.
namespace hiertest {

// 테스트 프로세스에 하나만 두는 헤드리스 GUI 앱.
inline void ensureGuiApp() {
  static int argc = 1;
  static char name[] = "hier_tests";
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

// tabIndex 속성을 가진 미리보기(HierPreview)를 찾는다.
inline QQuickItem* previewItem(QQuickItem* root) {
  if (root->property("tabIndex").isValid()) { return root; }
  for (QQuickItem* c : root->childItems()) {
    QQuickItem* hit = previewItem(c);
    if (hit != nullptr) { return hit; }
  }
  return nullptr;
}

// 지금 보이는 스크롤 영역(트리 ListView 또는 텍스트 ScrollView).
inline QQuickItem* visibleFlickable(QQuickItem* root) {
  if (root->isVisible() && root->property("contentY").isValid() &&
      root->property("contentHeight").isValid()) {
    return root;
  }
  for (QQuickItem* c : root->childItems()) {
    QQuickItem* hit = visibleFlickable(c);
    if (hit != nullptr) { return hit; }
  }
  return nullptr;
}

inline QQuickItem* visibleScrollBar(QQuickItem* root) {
  const QString cls = QString::fromLatin1(root->metaObject()->className());
  if (cls.contains("ScrollBar") && root->isVisible()) { return root; }
  for (QQuickItem* c : root->childItems()) {
    QQuickItem* hit = visibleScrollBar(c);
    if (hit != nullptr) { return hit; }
  }
  return nullptr;
}

// 스크롤바에서 실제 손잡이(트랙보다 짧은 자식)를 꺼낸다.
inline QQuickItem* scrollThumb(QQuickItem* bar) {
  for (QQuickItem* c : bar->childItems()) {
    if (c->height() < bar->height() - 1.0) { return c; }
  }
  return nullptr;
}

inline void waitLoad(HierAppController& ctl) {
  QElapsedTimer t;
  t.start();
  while (t.elapsed() < 20000) {
    QTest::qWait(50);
    const QString st = ctl.load().value("state").toString();
    if (st == "done" || st == "error") { return; }
  }
}

inline bool writeText(const QString& path, const QByteArray& body) {
  QFile f(path);
  return f.open(QIODevice::WriteOnly) && f.write(body) == body.size();
}

// top + sub + 쓰이지 않는 모듈 60개(미연결 목록이 넘칠 만큼).
inline bool makeFixture(const QString& dir) {
  const QString leaf = QStringLiteral(
      "module %1 (input logic clk, input logic d, output logic q);\n"
      "  assign q = d;\nendmodule\n");
  bool ok = writeText(dir + "/top.sv",
      "module top (input logic clk, input logic d, output logic q);\n"
      "  sub u_sub (.clk(clk), .d(d), .q(q));\nendmodule\n");
  ok = ok && writeText(dir + "/sub.sv", leaf.arg("sub").toUtf8());
  for (int i = 0; i < 60 && ok; ++i) {
    const QString name =
        QStringLiteral("unused_%1").arg(i, 2, 10, QLatin1Char('0'));
    ok = writeText(dir + "/" + name + ".sv", leaf.arg(name).toUtf8());
  }
  return ok;
}

inline void clickItem(QQuickWindow* win, QQuickItem* item) {
  const QPointF c =
      item->mapToScene(QPointF(item->width() / 2, item->height() / 2));
  QMouseEvent press(QEvent::MouseButtonPress, c, win->mapToGlobal(c),
                    Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
  QMouseEvent release(QEvent::MouseButtonRelease, c, win->mapToGlobal(c),
                      Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
  QCoreApplication::sendEvent(win, &press);
  QCoreApplication::sendEvent(win, &release);
  QTest::qWait(120);
}

// 영역 가운데로 휠을 notches칸 내린다.
inline void wheelDown(QQuickWindow* win, QQuickItem* target, int notches) {
  const QPointF c =
      target->mapToScene(QPointF(target->width() / 2, target->height() / 2));
  const QPointF g = win->mapToGlobal(c);
  for (int i = 0; i < notches; ++i) {
    QWheelEvent ev(c, g, QPoint(), QPoint(0, -120), Qt::NoButton,
                   Qt::NoModifier, Qt::NoScrollPhase, false);
    QCoreApplication::sendEvent(win, &ev);
    QTest::qWait(40);
  }
  QTest::qWait(100);
}

}  // namespace hiertest
