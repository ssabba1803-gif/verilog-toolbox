#include <gtest/gtest.h>
#ifdef TOP_TEST_HAS_GUI
#include <QCoreApplication>
#include <QEventLoop>
#include <QPointF>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickView>
#include <QTimer>
#include <QUrl>
#include <QWheelEvent>
#include "backend/TopAppController.h"
#include "verify_gui_util.h"

namespace {

void spin(int ms) {
  QEventLoop loop;
  QTimer::singleShot(ms, &loop, &QEventLoop::quit);
  loop.exec();
}

QWheelEvent wheelAt(const QPointF& pos, int dy,
                    Qt::KeyboardModifiers mods) {
  return QWheelEvent(pos, pos, QPoint(), QPoint(0, dy), Qt::NoButton, mods,
                     Qt::NoScrollPhase, false);
}

}  // namespace

TEST(TopDiagramZoom, CtrlWheelZoomsCursorAndClamps) {
  vtest::ensureGuiApp();
  TopAppController ctl;
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  ASSERT_TRUE(ctl.ui().value("diagramHas").toBool());
  QQuickView view;
  view.setResizeMode(QQuickView::SizeRootObjectToView);
  const char* ctxName = "topBuilder";
  view.rootContext()->setContextProperty(ctxName, &ctl);
  view.setSource(QUrl("qrc:/qt/qml/TopUi/TopBuilderPage.qml"));
  view.resize(1280, 800);
  view.show();
  spin(80);
  QQuickItem* root = view.rootObject();
  ASSERT_NE(root, nullptr);
  QQuickItem* panel = root->findChild<QQuickItem*>("diagramPanel");
  QQuickItem* flick = root->findChild<QQuickItem*>("diagramView");
  ASSERT_NE(panel, nullptr);
  ASSERT_NE(flick, nullptr);
  ASSERT_GT(panel->width(), 100.0);
  const QPointF c = panel->mapToScene(
      QPointF(panel->width() / 2.0, panel->height() / 2.0));
  EXPECT_DOUBLE_EQ(panel->property("zoom").toDouble(), 1.0);
  // Ctrl 없이 휠: 확대되지 않는다(세로 스크롤 몫).
  QWheelEvent plain = wheelAt(c, 120, Qt::NoModifier);
  QCoreApplication::sendEvent(&view, &plain);
  EXPECT_DOUBLE_EQ(panel->property("zoom").toDouble(), 1.0);
  // Ctrl+휠 한 칸(120): 1.2배.
  QWheelEvent ctrl = wheelAt(c, 120, Qt::ControlModifier);
  QCoreApplication::sendEvent(&view, &ctrl);
  EXPECT_NEAR(panel->property("zoom").toDouble(), 1.2, 0.01);
  for (int i = 0; i < 12; ++i) {
    QWheelEvent up = wheelAt(c, 120, Qt::ControlModifier);
    QCoreApplication::sendEvent(&view, &up);
  }
  EXPECT_NEAR(panel->property("zoom").toDouble(), 4.0, 0.001);
  for (int i = 0; i < 30; ++i) {
    QWheelEvent down = wheelAt(c, -120, Qt::ControlModifier);
    QCoreApplication::sendEvent(&view, &down);
  }
  EXPECT_NEAR(panel->property("zoom").toDouble(), 0.25, 0.001);
  QMetaObject::invokeMethod(panel, "resetZoom");
  EXPECT_DOUBLE_EQ(panel->property("zoom").toDouble(), 1.0);
  view.close();
}

TEST(TopDiagramZoom, PlainAndShiftWheelScroll) {
  vtest::ensureGuiApp();
  TopAppController ctl;
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  QQuickView view;
  view.setResizeMode(QQuickView::SizeRootObjectToView);
  const char* ctxName = "topBuilder";
  view.rootContext()->setContextProperty(ctxName, &ctl);
  view.setSource(QUrl("qrc:/qt/qml/TopUi/TopBuilderPage.qml"));
  view.resize(1280, 800);
  view.show();
  spin(80);
  QQuickItem* root = view.rootObject();
  QQuickItem* panel = root->findChild<QQuickItem*>("diagramPanel");
  QQuickItem* flick = root->findChild<QQuickItem*>("diagramView");
  ASSERT_NE(panel, nullptr);
  ASSERT_NE(flick, nullptr);
  const QPointF c = panel->mapToScene(
      QPointF(panel->width() / 2.0, panel->height() / 2.0));
  for (int i = 0; i < 4; ++i) {
    QWheelEvent up = wheelAt(c, 120, Qt::ControlModifier);
    QCoreApplication::sendEvent(&view, &up);
  }
  EXPECT_GT(panel->property("zoom").toDouble(), 1.9);
  flick->setProperty("contentX", 0.0);
  flick->setProperty("contentY", 0.0);
  QWheelEvent down = wheelAt(c, -120, Qt::NoModifier);
  QCoreApplication::sendEvent(&view, &down);
  EXPECT_GT(flick->property("contentY").toDouble(), 0.0);
  flick->setProperty("contentX", 0.0);
  flick->setProperty("contentY", 0.0);
  QWheelEvent shift = wheelAt(c, -120, Qt::ShiftModifier);
  QCoreApplication::sendEvent(&view, &shift);
  EXPECT_GT(flick->property("contentX").toDouble(), 0.0);
  EXPECT_DOUBLE_EQ(flick->property("contentY").toDouble(), 0.0);
  view.close();
}
#endif
