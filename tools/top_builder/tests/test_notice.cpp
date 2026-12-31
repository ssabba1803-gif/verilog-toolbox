#include <gtest/gtest.h>
#ifdef TOP_TEST_HAS_GUI
#include <QEventLoop>
#include <QString>
#include <QTemporaryDir>
#include <QTimer>
#include <QVariantMap>
#include "backend/TopAppController.h"
#include "verify_gui_util.h"

namespace {

void spin(int ms) {
  QEventLoop loop;
  QTimer::singleShot(ms, &loop, &QEventLoop::quit);
  loop.exec();
}

bool waitDone(const TopAppController& ctl, int timeoutMs) {
  int spent = 0;
  while (spent < timeoutMs) {
    const QVariantMap ui = ctl.ui();
    if (ui.value("pipelineState").toString() == "done" &&
        !ui.value("pipelineActive").toBool()) {
      return true;
    }
    spin(20);
    spent += 20;
  }
  return false;
}

}  // namespace

TEST(TopNotice, SaveVerilogAnnouncesPathOrFailure) {
  vtest::ensureGuiApp();
  TopAppController ctl;
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  QTemporaryDir tmp;
  const QString out = tmp.filePath("basic.v");
  ctl.saveVerilog(out);
  const QVariantMap okUi = ctl.ui();
  EXPECT_EQ(okUi.value("noticeKind").toString(), QString("ok"));
  EXPECT_EQ(okUi.value("noticeText").toString(),
            QString("저장 완료 · ") + out);
  ctl.saveVerilog("");
  const QVariantMap badUi = ctl.ui();
  EXPECT_EQ(badUi.value("noticeKind").toString(), QString("error"));
  EXPECT_TRUE(badUi.value("noticeText").toString().startsWith("저장 실패"));
}

TEST(TopNotice, PipelineCompletionAnnouncesTopFile) {
  vtest::ensureGuiApp();
  TopAppController ctl;
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  ctl.startPipeline();
  ASSERT_TRUE(waitDone(ctl, 30000));
  const QVariantMap ui = ctl.ui();
  EXPECT_EQ(ui.value("noticeKind").toString(), QString("ok"));
  EXPECT_EQ(ui.value("noticeText").toString(),
            QString("실행 완료 · Top 파일 생성됨 (basic.v)"));
}

TEST(TopNotice, OpenFolderFailureAnnouncesReason) {
  vtest::ensureGuiApp();
  TopAppController ctl;
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/no_such_folder");
  const QVariantMap ui = ctl.ui();
  EXPECT_EQ(ui.value("noticeKind").toString(), QString("error"));
  EXPECT_TRUE(ui.value("noticeText").toString().contains("불러오기 실패"));
}
#endif
