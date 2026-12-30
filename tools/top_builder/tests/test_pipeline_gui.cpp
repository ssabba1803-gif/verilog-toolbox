#include <gtest/gtest.h>
#ifdef TOP_TEST_HAS_GUI
#include <QElapsedTimer>
#include <QEventLoop>
#include <QString>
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
  EXPECT_EQ(static_cast<int>(ui.value("pipelineSteps").toList().size()), 2);
  EXPECT_EQ(piped(ui, "status", 0), "PASS");
  EXPECT_EQ(piped(ui, "status", 1), "PASS");
  const QString log = ui.value("pipelineLog").toString();
  EXPECT_TRUE(log.contains("[1/2] 엑셀 다시 읽기"));
  EXPECT_TRUE(log.contains("[2/2] Top Verilog 생성 — PASS"));
  EXPECT_TRUE(log.contains("▶ 파이프라인 완료"));
  EXPECT_TRUE(ui.value("diagramHas").toBool());
#endif
}

TEST(TopPipelineGui, PipelineRefreshesDiagram) {
  vtest::ensureGuiApp();
  TopAppController ctl;
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  ctl.openFolder(QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic");
  const QString before = ctl.ui().value("diagramUrl").toString();
  ctl.startPipeline();
  ASSERT_TRUE(waitPipeline(ctl, "done"));
  const QVariantMap ui = ctl.ui();
  EXPECT_TRUE(ui.value("diagramHas").toBool());
  EXPECT_FALSE(ui.value("diagramUrl").toString().isEmpty());
  EXPECT_EQ(ui.value("pipelineState").toString(), "done");
  EXPECT_TRUE(ui.value("diagramSelected").toString().isEmpty());
  Q_UNUSED(before);
#endif
}
#endif
