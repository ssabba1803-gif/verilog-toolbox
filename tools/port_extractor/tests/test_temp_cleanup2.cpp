#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "TempCleanup.h"
#include "TempCleanupMatch.h"

namespace {
QString mkDir(const QTemporaryDir& tmp, const QString& name) {
  const QString p = tmp.filePath(name);
  QDir().mkpath(p);
  return p;
}

QString mkFile(const QTemporaryDir& tmp, const QString& name) {
  const QString p = tmp.filePath(name);
  QFile f(p);
  if (f.open(QIODevice::WriteOnly)) { f.write("x"); }
  f.close();
  return p;
}

qint64 deadPid(qint64 start) {
  qint64 p = start;
  while (toolbox::isProcessAlive(p)) { ++p; }
  return p;
}

// TimeStamp.cpp uniqueToken과 같은 모양의 vpe 임시 작업 폴더 이름.
QString vpeWorkName(qint64 pid) {
  return QString("vpe_20270101_120000_123_%1_ab12").arg(pid);
}
}  // namespace

TEST(TempCleanup, RemovesBuilderCopyAndHierLeftovers) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 future = QDateTime::currentSecsSinceEpoch() + 25 * 60 * 60 + 60;
  const qint64 dead = deadPid(3000000);
  const QString oldCopy = mkFile(tmp, "top_builder_123_456_7890abcd.xlsx");
  const QString oldHierX = mkFile(tmp, "vt_hier_0123456789abcdef.xlsx");
  const QString oldStage =
      mkDir(tmp, "vt_hier_1700000000000_" + QString::number(dead));
  const QString oldBase = mkDir(tmp, "verilog-port-extractor");
  mkDir(tmp, "verilog-port-extractor/" + vpeWorkName(dead));
  const QString keepCopy = mkFile(tmp, "top_builder_notes.txt");
  const QString keepHier = mkFile(tmp, "vt_hier_notes.pptx");
  const QString keepStageName = mkDir(tmp, "vt_hier_notapid");
  toolbox::TempCleanupOptions opt;
  opt.tempDir = tmp.path();
  opt.currentPid = 222;
  opt.nowSec = future;
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 4);
  EXPECT_FALSE(QFileInfo::exists(oldCopy));
  EXPECT_FALSE(QFileInfo::exists(oldHierX));
  EXPECT_FALSE(QFileInfo::exists(oldStage));
  EXPECT_FALSE(QFileInfo::exists(oldBase));
  EXPECT_TRUE(QFileInfo::exists(keepCopy));
  EXPECT_TRUE(QFileInfo::exists(keepHier));
  EXPECT_TRUE(QFileInfo::exists(keepStageName));
}

TEST(TempCleanup, KeepsStageAndWorkDirOfLivePid) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 self = QCoreApplication::applicationPid();
  const qint64 dead = deadPid(self + 100000);
  const QString liveStage =
      mkDir(tmp, "vt_hier_1700000000001_" + QString::number(self));
  const QString base = mkDir(tmp, "verilog-port-extractor");
  mkDir(tmp, "verilog-port-extractor/" + vpeWorkName(self));
  const QString deadStage =
      mkDir(tmp, "vt_hier_1700000000002_" + QString::number(dead));
  toolbox::TempCleanupOptions opt;
  opt.tempDir = tmp.path();
  opt.currentPid = (self == 1) ? 2 : 1;
  opt.nowSec = QDateTime::currentSecsSinceEpoch() + 25 * 60 * 60;
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 1);
  EXPECT_TRUE(QFileInfo::exists(liveStage));
  EXPECT_TRUE(QFileInfo::exists(base));
  EXPECT_FALSE(QFileInfo::exists(deadStage));
}

TEST(TempCleanup, MatchRulesAcceptOnlyGeneratedNames) {
  qint64 pid = -1;
  EXPECT_TRUE(toolbox::tempcleanup::workDirPid(
      "vpe_20270101_120000_345_777_ab12", &pid));
  EXPECT_EQ(pid, 777);
  EXPECT_FALSE(toolbox::tempcleanup::workDirPid(
      "vpe_20270101_120000_345_777", &pid));
  EXPECT_TRUE(toolbox::tempcleanup::isTempFileName("top_builder_1_2_3.xlsx"));
  EXPECT_TRUE(toolbox::tempcleanup::isTempFileName("vt_hier_abc.xlsx"));
  EXPECT_FALSE(toolbox::tempcleanup::isTempFileName("vt_hier_1_2"));
  EXPECT_TRUE(toolbox::tempcleanup::hierStageDirPid(
      "vt_hier_1700000000000_99", &pid));
  EXPECT_EQ(pid, 99);
  EXPECT_FALSE(toolbox::tempcleanup::hierStageDirPid("vt_hier_abc", &pid));
}
