#include <gtest/gtest.h>
#ifdef TOP_TEST_HAS_GUI
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <functional>
#include "backend/TopAppController.h"
#include "verify_gui_util.h"

namespace {
void spin(int ms) {
  QEventLoop loop;
  QTimer::singleShot(ms, &loop, &QEventLoop::quit);
  loop.exec();
}
bool waitUntil(const std::function<bool()>& pred, int timeoutMs) {
  QElapsedTimer timer;
  timer.start();
  while (!pred() && timer.elapsed() < timeoutMs) { spin(10); }
  return pred();
}
QString piped(const QVariantMap& ui, const QString& key, int index) {
  const QVariantList steps = ui.value("pipelineSteps").toList();
  if (index < 0 || index >= steps.size()) { return QString(); }
  return steps.at(index).toMap().value(key).toString();
}
bool waitPipeline(const TopAppController& ctl, const QString& state) {
  return waitUntil([&ctl, state] {
    const QVariantMap ui = ctl.ui();
    return ui.value("pipelineState").toString() == state &&
        !ui.value("pipelineActive").toBool();
  }, 30000);
}
}  // namespace

TEST(TopPipelineGui, RunStopRestartPipeline) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  EXPECT_EQ(ctl.ui().value("pipelineState").toString(), "idle");
  ctl.setPipelineStepDelayForTest(150);
  ctl.startPipeline();
  EXPECT_TRUE(ctl.ui().value("pipelineRunning").toBool());
  spin(40);
  ctl.stopPipeline();
  EXPECT_EQ(ctl.ui().value("pipelineState").toString(), "cancelled");
  ASSERT_TRUE(waitPipeline(ctl, "cancelled"));
  const QVariantMap cancelledUi = ctl.ui();
  EXPECT_FALSE(cancelledUi.value("pipelineRunning").toBool());
  EXPECT_TRUE(cancelledUi.value("pipelineLog").toString()
                  .contains("CANCELLED"));
  bool cancelledStep = false;
  for (const QVariant& v : cancelledUi.value("pipelineSteps").toList()) {
    if (v.toMap().value("status").toString() == "CANCELLED") {
      cancelledStep = true;
    }
  }
  EXPECT_TRUE(cancelledStep);
  ctl.setPipelineStepDelayForTest(0);
  ctl.startPipeline();
  ASSERT_TRUE(waitPipeline(ctl, "done"));
  const QVariantMap ui = ctl.ui();
  EXPECT_EQ(ui.value("pipelineOverall").toString(), "PASS");
  EXPECT_EQ(piped(ui, "status", 0), "PASS");
  EXPECT_EQ(piped(ui, "status", 1), "PASS");
  EXPECT_EQ(piped(ui, "status", 2), "PASS");
  EXPECT_EQ(piped(ui, "status", 4), "SKIP");
  EXPECT_TRUE(piped(ui, "detail", 4).contains("파일 없음"));
  const QString log = ui.value("pipelineLog").toString();
  EXPECT_TRUE(log.contains("[1/5] 엑셀 다시 읽기"));
  EXPECT_TRUE(log.contains("[5/5] 외부 top.v 검증 — SKIP (파일 없음)"));
  EXPECT_TRUE(log.contains("▶ 파이프라인 완료"));
  EXPECT_TRUE(ui.value("verifyRan").toBool());
  EXPECT_TRUE(ui.value("verifyOk").toBool());
  EXPECT_TRUE(ui.value("diagramHas").toBool());
#endif
}

TEST(TopPipelineGui, MissingToolLogsSkipNotFail) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  ctl.setSimToolsAvailableForTest(false);
  ctl.startPipeline();
  ASSERT_TRUE(waitPipeline(ctl, "done"));
  const QVariantMap ui = ctl.ui();
  EXPECT_EQ(piped(ui, "status", 2), "PASS");
  EXPECT_EQ(piped(ui, "status", 3), "SKIP");
  EXPECT_TRUE(piped(ui, "detail", 3).contains("툴 없음"));
  EXPECT_TRUE(ui.value("pipelineLog").toString()
                  .contains("[4/5] L2 스텁 시뮬레이션 — SKIP (툴 없음)"));
  EXPECT_EQ(ui.value("pipelineState").toString(), "done");
#endif
}

TEST(TopPipelineGui, ExternalTopVerifiedWhenPresent) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString src = QString::fromUtf8(TOP_FIXTURE_DIR) + "/concat_roundtrip";
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString dir = tmp.path();
  const QFileInfoList files = QDir(src).entryInfoList(
      QStringList{"*.xlsx"}, QDir::Files);
  for (const QFileInfo& fi : files) {
    ASSERT_TRUE(QFile::copy(fi.absoluteFilePath(),
                            QDir(dir).filePath(fi.fileName())));
  }
  ctl.openFolder(dir);
  const QString code = ctl.ui().value("codeText").toString();
  ASSERT_FALSE(code.isEmpty());
  QFile f(QDir(dir).filePath("top.v"));
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write(code.toUtf8());
  f.close();
  ctl.startPipeline();
  ASSERT_TRUE(waitPipeline(ctl, "done"));
  const QVariantMap ui = ctl.ui();
  EXPECT_EQ(piped(ui, "status", 4), "PASS");
  EXPECT_TRUE(ui.value("pipelineLog").toString()
                  .contains("[5/5] 외부 top.v 검증 — PASS"));
  EXPECT_EQ(ui.value("pipelineOverall").toString(), "PASS");
#endif
}
#endif
