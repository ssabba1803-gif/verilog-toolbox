#include <gtest/gtest.h>
#ifdef ST_TEST_HAS_GUI
#include <QSignalSpy>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QUrl>
#include <memory>
#include "backend/HierAppController.h"
#include "backend/StAppController.h"
#include "st_qml_util.h"

// Signal Tracer 상단의 [← Hier Tree] 버튼: 셸에 Hier Tree 화면 복귀를 요청한다.
TEST(StQmlBack, HeaderButtonRequestsHierTree) {
  sttest::ensureGuiApp();
  HierAppController hier;
  StAppController st(&hier);
  QQmlEngine engine;
  const char* hierName = "hierExtractor";  // 셸과 같은 컨텍스트 이름
  const char* stName = "signalTracer";
  engine.rootContext()->setContextProperty(hierName, &hier);
  engine.rootContext()->setContextProperty(stName, &st);
  QQmlComponent comp(&engine, QUrl("qrc:/qt/qml/StUi/StPage.qml"));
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
  QTest::qWait(250);
  QQuickItem* btn = sttest::byName(root, QStringLiteral("stBackButton"));
  ASSERT_NE(btn, nullptr);
  EXPECT_TRUE(btn->isVisible());
  EXPECT_GT(btn->width(), 60.0);
  QSignalSpy spy(root, SIGNAL(navigateRequested(QString)));
  ASSERT_TRUE(spy.isValid());
  sttest::clickItem(&win, btn);
  ASSERT_EQ(spy.count(), 1);
  EXPECT_EQ(spy.takeFirst().at(0).toString(),
            QStringLiteral("hierarchy_extractor"));
}
#endif
