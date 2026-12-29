#include <gtest/gtest.h>
#ifdef TOP_TEST_HAS_GUI
#include <QFile>
#include <QString>
#include <QTemporaryDir>
#include <QVariantList>
#include <QVariantMap>
#include "backend/TopAppController.h"
#include "verify_gui_util.h"

TEST(TopVerifyQt, ControllerRunsVerifyAndSavesReport) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic";
  ctl.openFolder(dir);
  const QVariantMap ui = ctl.ui();
  EXPECT_TRUE(ui.value("verifyRan").toBool());
  EXPECT_TRUE(ui.value("verifyOk").toBool());
  EXPECT_EQ(ui.value("verifyFailCount").toInt(), 0);
  EXPECT_EQ(ui.value("verifySkipCount").toInt(), 2);
  EXPECT_TRUE(ui.value("verifyBadgeShort").toString().contains("경고"));
  EXPECT_FALSE(ui.value("verifyItems").toList().isEmpty());
  ctl.setVerifyFilter("skip");
  EXPECT_EQ(ctl.ui().value("verifyItems").toList().size(), 2);
  ctl.setVerifyFilter("fail");
  EXPECT_TRUE(ctl.ui().value("verifyItems").toList().isEmpty());
  ctl.setVerifyAfterBuild(false);
  EXPECT_FALSE(ctl.ui().value("verifyAfterBuild").toBool());
  ctl.verifyNow();
  EXPECT_TRUE(ctl.ui().value("verifyRan").toBool());
  QTemporaryDir tmp;
  const QString txt = tmp.filePath("report.txt");
  ctl.saveVerifyReport(txt);
  QFile f(txt);
  ASSERT_TRUE(f.open(QIODevice::ReadOnly));
  EXPECT_TRUE(QString::fromUtf8(f.readAll()).contains("판정: PASS"));
  const QString csv = tmp.filePath("report.csv");
  ctl.saveVerifyReport(csv);
  QFile g(csv);
  ASSERT_TRUE(g.open(QIODevice::ReadOnly));
  EXPECT_TRUE(QString::fromUtf8(g.readAll()).startsWith("status,"));
#endif
}
#endif
