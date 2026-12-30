#include <gtest/gtest.h>
#ifdef STUB_TEST_HAS_GUI
#include <QFile>
#include <QList>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQmlError>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <QUrl>
#include <memory>
#include "backend/StubAppController.h"
#include "stub_gui_util.h"

TEST(StubQml, PageLoadsHeadlessWithoutWarnings) {
  stubtest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString src = QString::fromUtf8(STUB_FIXTURE_DIR) + "/video_apb.v";
  ASSERT_TRUE(QFile::copy(src, tmp.filePath("video_apb.v")));
  StubAppController ctl;
  ctl.openFile(tmp.filePath("video_apb.v"));
  QQmlEngine engine;
  QStringList warns;
  QObject::connect(&engine, &QQmlEngine::warnings,
      [&warns](const QList<QQmlError>& list) {
        for (const QQmlError& e : list) { warns << e.toString(); }
      });
  const char* ctxName = "stubGen";
  engine.rootContext()->setContextProperty(ctxName, &ctl);
  QQmlComponent comp(&engine, QUrl("qrc:/qt/qml/StubUi/StubGenPage.qml"));
  for (const QQmlError& e : comp.errors()) { warns << e.toString(); }
  EXPECT_TRUE(comp.errors().isEmpty()) << warns.join("\n").toStdString();
  std::unique_ptr<QObject> root(comp.create());
  EXPECT_NE(root.get(), nullptr);
  EXPECT_TRUE(warns.isEmpty()) << warns.join("\n").toStdString();
}

TEST(StubQml, EmptyPageLoadsHeadless) {
  stubtest::ensureGuiApp();
  StubAppController ctl;
  QQmlEngine engine;
  QStringList warns;
  QObject::connect(&engine, &QQmlEngine::warnings,
      [&warns](const QList<QQmlError>& list) {
        for (const QQmlError& e : list) { warns << e.toString(); }
      });
  const char* ctxName = "stubGen";
  engine.rootContext()->setContextProperty(ctxName, &ctl);
  QQmlComponent comp(&engine, QUrl("qrc:/qt/qml/StubUi/StubGenPage.qml"));
  std::unique_ptr<QObject> root(comp.create());
  EXPECT_NE(root.get(), nullptr);
  EXPECT_TRUE(warns.isEmpty()) << warns.join("\n").toStdString();
}
#endif
