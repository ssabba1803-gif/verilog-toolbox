#include <gtest/gtest.h>
#ifdef HIER_TEST_HAS_GUI
#include <QSignalSpy>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QUrl>
#include <memory>
#include "backend/HierAppController.h"
#include "hier_qml_util.h"

// Hier Tree 상단의 [Signal Tracer 열기] 버튼: Hier Tree 화면(폴더·결과·탭)은
// 그대로 둔 채 셸에 signal_tracer 화면 전환을 요청한다.
TEST(HierQmlSignalEntry, HeaderButtonRequestsSignalTracer) {
  hiertest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  ASSERT_TRUE(hiertest::makeFixture(tmp.path()));
  HierAppController ctl;
  ctl.openFolder(tmp.path());
  QTest::qWait(150);
  hiertest::waitLoad(ctl);
  ctl.selectTop(QStringLiteral("top"));
  QTest::qWait(150);
  hiertest::waitLoad(ctl);
  QTest::qWait(150);
  QQmlEngine engine;
  const char* hierName = "hierExtractor";  // 셸과 같은 컨텍스트 이름
  engine.rootContext()->setContextProperty(hierName, &ctl);
  QQmlComponent comp(&engine, QUrl("qrc:/qt/qml/HierUi/HierPage.qml"));
  std::unique_ptr<QObject> obj(comp.create());
  ASSERT_NE(obj.get(), nullptr) << comp.errorString().toStdString();
  QQuickItem* root = qobject_cast<QQuickItem*>(obj.get());
  ASSERT_NE(root, nullptr);
  QQuickWindow win;
  win.resize(1100, 700);
  root->setParentItem(win.contentItem());
  root->setSize(QSizeF(1100, 700));
  win.show();
  ASSERT_TRUE(QTest::qWaitForWindowExposed(&win));
  QTest::qWait(200);
  QQuickItem* btn =
      hiertest::byName(root, QStringLiteral("hierSignalTracerButton"));
  ASSERT_NE(btn, nullptr);
  EXPECT_TRUE(btn->isVisible());
  EXPECT_GT(btn->width(), 90.0);
  EXPECT_LT(btn->x() + btn->width(), root->width());
  QSignalSpy spy(root, SIGNAL(navigateRequested(QString)));
  ASSERT_TRUE(spy.isValid());
  hiertest::clickItem(&win, btn);
  ASSERT_EQ(spy.count(), 1);
  EXPECT_EQ(spy.takeFirst().at(0).toString(), QStringLiteral("signal_tracer"));
}
#endif
