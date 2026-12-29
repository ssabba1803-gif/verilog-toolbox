#include <gtest/gtest.h>
#include <QRegularExpression>
#ifdef TOP_TEST_HAS_GUI
#include <QFile>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>
#include "backend/TopAppController.h"
#include "verify_gui_util.h"

TEST(TopVerifyExtQt, ExternalVerifyAndEmitL2Tb) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) +
      "/concat_roundtrip";
  ctl.openFolder(dir);
  const QString code = ctl.ui().value("codeText").toString();
  ASSERT_FALSE(code.isEmpty());
  QTemporaryDir tmp;
  const QString ext = tmp.filePath("external.v");
  QFile a(ext);
  ASSERT_TRUE(a.open(QIODevice::WriteOnly));
  a.write(code.toUtf8());
  a.close();
  ctl.verifyExternalFile(ext);
  EXPECT_TRUE(ctl.ui().value("verifyRan").toBool());
  EXPECT_TRUE(ctl.ui().value("verifyOk").toBool());
  EXPECT_TRUE(ctl.ui().value("statusText").toString().contains("외부 top.v"));
  const QString tb = tmp.filePath("l2_tb.v");
  ctl.emitL2Tb(tb);
  QFile b(tb);
  ASSERT_TRUE(b.open(QIODevice::ReadOnly));
  EXPECT_TRUE(QString::fromUtf8(b.readAll()).contains("L2_SUMMARY"));
  const QString bad = tmp.filePath("bad.v");
  QFile c(bad);
  ASSERT_TRUE(c.open(QIODevice::WriteOnly));
  const QRegularExpression yRe(".y\\s*\\(y_out\\)");
  c.write(QString(code).replace(yRe, ".y (bb)").toUtf8());
  c.close();
  ctl.verifyExternalFile(bad);
  EXPECT_FALSE(ctl.ui().value("verifyOk").toBool());
#endif
}
#endif
