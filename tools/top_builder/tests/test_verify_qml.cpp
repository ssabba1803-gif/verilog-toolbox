#include <gtest/gtest.h>
#ifdef TOP_TEST_HAS_GUI
#include <memory>
#include <QList>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQmlError>
#include "backend/TopAppController.h"
#include "verify_gui_util.h"

TEST(TopVerifyQt, QmlPageLoadsHeadlessWithoutWarnings) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
#endif
  QQmlEngine engine;
  QStringList warns;
  QObject::connect(&engine, &QQmlEngine::warnings,
      [&warns](const QList<QQmlError>& list) {
        for (const QQmlError& e : list) { warns << e.toString(); }
      });
  const char* ctxName = "topBuilder";
  engine.rootContext()->setContextProperty(ctxName, &ctl);
  QQmlComponent comp(&engine,
                     QUrl("qrc:/qt/qml/TopUi/TopBuilderPage.qml"));
  for (const QQmlError& e : comp.errors()) { warns << e.toString(); }
  EXPECT_TRUE(comp.errors().isEmpty())
      << warns.join("\n").toStdString();
  std::unique_ptr<QObject> root(comp.create());
  EXPECT_NE(root.get(), nullptr);
  EXPECT_TRUE(warns.isEmpty()) << warns.join("\n").toStdString();
}
#endif
