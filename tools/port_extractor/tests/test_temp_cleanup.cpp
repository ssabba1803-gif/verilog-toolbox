#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "TempCleanup.h"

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

// 이 환경에 살아 있지 않은 PID를 찾는다(미리보기 폴더 이름에 쓴다).
qint64 deadPid(qint64 start) {
  qint64 p = start;
  while (toolbox::isProcessAlive(p)) { ++p; }
  return p;
}
}  // namespace

TEST(TempCleanup, RemovesOnlyOldGeneratedLeftovers) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 now = QDateTime::currentSecsSinceEpoch();
  // nowSec를 25시간 뒤로 두면 지금 만든 항목도 모두 24시간 넘게 지난
  // 것으로 보인다(mtime을 조작하지 않아도 된다).
  const qint64 future = now + 25 * 60 * 60 + 60;
  const qint64 d1 = deadPid(3000000);
  const qint64 d2 = deadPid(d1 + 1);
  const qint64 d3 = deadPid(d2 + 1);
  const QString oldSt = mkDir(tmp, "verilog-toolbox-st-" + QString::number(d1));
  const QString curSt = mkDir(tmp, "verilog-toolbox-st-222");
  const QString oldTop =
      mkDir(tmp, "verilog-toolbox-top-" + QString::number(d2));
  const QString oldTb = mkDir(tmp, "verilog_toolbox_tb_" + QString::number(d3));
  const QString badPidDir = mkDir(tmp, "verilog-toolbox-st-abc");
  const QString otherDir = mkDir(tmp, "other-folder");
  const QString oldTmp = mkFile(tmp, ".topbuilder_1_2_3.tmp");
  const QString oldEdit = mkFile(tmp, "top_edit_1_2_3.xlsx");
  const QString oldPptx = mkFile(tmp, "vt_st_abc.pptx");
  const QString keepEdit = mkFile(tmp, "top_edit_notes.txt");
  const QString keepOther = mkFile(tmp, "unrelated.tmp");
  toolbox::TempCleanupOptions opt;
  opt.tempDir = tmp.path();
  opt.currentPid = 222;
  opt.nowSec = future;
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 6);
  EXPECT_FALSE(QFileInfo::exists(oldSt));
  EXPECT_FALSE(QFileInfo::exists(oldTop));
  EXPECT_FALSE(QFileInfo::exists(oldTb));
  EXPECT_FALSE(QFileInfo::exists(oldTmp));
  EXPECT_FALSE(QFileInfo::exists(oldEdit));
  EXPECT_FALSE(QFileInfo::exists(oldPptx));
  EXPECT_TRUE(QFileInfo::exists(curSt));
  EXPECT_TRUE(QFileInfo::exists(badPidDir));
  EXPECT_TRUE(QFileInfo::exists(otherDir));
  EXPECT_TRUE(QFileInfo::exists(keepEdit));
  EXPECT_TRUE(QFileInfo::exists(keepOther));
}

TEST(TempCleanup, KeepsFreshItemsAndIgnoresMissingDir) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 dead = deadPid(3000000);
  const QString stCur =
      mkDir(tmp, "verilog-toolbox-st-" + QString::number(dead));
  const QString tmpFile = mkFile(tmp, ".topbuilder_9_9_9.tmp");
  const QString pptx = mkFile(tmp, "vt_st_fresh.pptx");
  toolbox::TempCleanupOptions opt;
  opt.tempDir = tmp.path();
  opt.currentPid = 777;
  opt.nowSec = QDateTime::currentSecsSinceEpoch();
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 0);
  EXPECT_TRUE(QFileInfo::exists(stCur));
  EXPECT_TRUE(QFileInfo::exists(tmpFile));
  EXPECT_TRUE(QFileInfo::exists(pptx));
  // 24시간이 지나면 현재 PID가 아닌 항목만 지운다.
  opt.nowSec += 25 * 60 * 60;
  opt.currentPid = 999;
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 3);
  EXPECT_FALSE(QFileInfo::exists(stCur));
  EXPECT_FALSE(QFileInfo::exists(tmpFile));
  EXPECT_FALSE(QFileInfo::exists(pptx));
  opt.tempDir = tmp.filePath("no-such-dir");
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 0);
}

TEST(TempCleanup, KeepsAliveOtherPidEvenWhenOld) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 self = QCoreApplication::applicationPid();
  ASSERT_GT(self, 0);
  EXPECT_TRUE(toolbox::isProcessAlive(self));
  const QString alive =
      mkDir(tmp, "verilog-toolbox-vpe-" + QString::number(self));
  const qint64 dead = deadPid(self + 100000);
  EXPECT_FALSE(toolbox::isProcessAlive(dead));
  const QString stale =
      mkDir(tmp, "verilog-toolbox-top-" + QString::number(dead));
  toolbox::TempCleanupOptions opt;
  opt.tempDir = tmp.path();
  opt.currentPid = (self == 1) ? 2 : 1;
  opt.nowSec = QDateTime::currentSecsSinceEpoch() + 25 * 60 * 60;
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 1);
  EXPECT_TRUE(QFileInfo::exists(alive));
  EXPECT_FALSE(QFileInfo::exists(stale));
}

TEST(TempCleanup, LeavesSymlinksUntouched) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 dead = deadPid(3000000);
  const QString target = mkDir(tmp, "keep-target");
  const QString link =
      tmp.filePath("verilog-toolbox-st-" + QString::number(dead));
  const bool linked = QFile::link(target, link);
  if (!linked || !QFileInfo(link).isSymLink()) {
    GTEST_SKIP() << "symlink creation unavailable";
  }
  toolbox::TempCleanupOptions opt;
  opt.tempDir = tmp.path();
  opt.currentPid = 1;
  opt.nowSec = QDateTime::currentSecsSinceEpoch() + 25 * 60 * 60;
  EXPECT_EQ(toolbox::cleanupStaleTempFiles(opt), 0);
  EXPECT_TRUE(QFileInfo(link).isSymLink());
  EXPECT_TRUE(QFileInfo::exists(target));
}
