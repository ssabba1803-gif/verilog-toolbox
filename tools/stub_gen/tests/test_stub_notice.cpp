#include <gtest/gtest.h>
#ifdef STUB_TEST_HAS_GUI
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>
#include "backend/StubAppController.h"
#include "stub_gui_util.h"

// 실행·저장 완료/실패를 파일명·경로가 담긴 토스트로 알리고 저장 대상
// 경로(원본 옆 <원본명>_stub.v)를 ui.savePath로 넘긴다.
TEST(StubNotice, RunAndSaveAnnounceFileAndPath) {
  stubtest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString src = QString::fromUtf8(STUB_FIXTURE_DIR) + "/video_apb.v";
  const QString orig = tmp.filePath("video_apb.v");
  ASSERT_TRUE(QFile::copy(src, orig));
  const QString dir = QFileInfo(orig).absolutePath();
  StubAppController ctl;
  ctl.openFile(orig);
  EXPECT_EQ(ctl.ui().value("savePath").toString(),
            tmp.filePath("video_apb_stub.v"));
  EXPECT_EQ(ctl.ui().value("toastSerial").toInt(), 0);

  ctl.run();
  QVariantMap ui = ctl.ui();
  const int serial0 = ui.value("toastSerial").toInt();
  EXPECT_GT(serial0, 0);
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("실행 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("video_apb_stub.v"));
  EXPECT_TRUE(ui.value("toastText").toString().contains(dir));

  const QString custom = tmp.filePath("custom_stub.v");
  ctl.saveStub(custom);
  ui = ctl.ui();
  const int serial1 = ui.value("toastSerial").toInt();
  EXPECT_GT(serial1, serial0);
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("저장 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("custom_stub.v"));
  EXPECT_EQ(ui.value("savePath").toString(), custom);

  ctl.saveStub(orig);
  ui = ctl.ui();
  EXPECT_FALSE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("저장 실패")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("video_apb.v"));
  EXPECT_GT(ui.value("toastSerial").toInt(), serial1);
}

// 저장에 실패하면(폴더 경로) 성공으로 보지 않고 오류 안내와 실패 토스트를 낸다.
TEST(StubNotice, SaveFailureShowsErrorAndFailureToast) {
  stubtest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString src = QString::fromUtf8(STUB_FIXTURE_DIR) + "/simple_comb.v";
  const QString orig = tmp.filePath("simple_comb.v");
  ASSERT_TRUE(QFile::copy(src, orig));
  StubAppController ctl;
  ctl.openFile(orig);
  const QString dirTarget = tmp.filePath("blocked");
  ASSERT_TRUE(QDir().mkpath(dirTarget));
  ctl.saveStub(dirTarget);
  const QVariantMap ui = ctl.ui();
  EXPECT_FALSE(ui.value("errorText").toString().isEmpty());
  EXPECT_TRUE(ui.value("statusText").toString().contains("저장하지 못했습니다"));
  EXPECT_FALSE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString().startsWith("저장 실패"));
  EXPECT_TRUE(ui.value("savedPath").toString().isEmpty());
}
#endif
