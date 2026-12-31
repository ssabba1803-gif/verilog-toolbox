#include <gtest/gtest.h>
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
}  // namespace

TEST(TempCleanup, RemovesOnlyOldGeneratedLeftovers) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const qint64 now = QDateTime::currentSecsSinceEpoch();
  // nowSec를 25시간 뒤로 두면 지금 만든 항목도 모두 24시간 넘게 지난
  // 것으로 보인다(mtime을 조작하지 않아도 된다).
  const qint64 future = now + 25 * 60 * 60 + 60;
  const QString oldSt = mkDir(tmp, "verilog-toolbox-st-111");
  const QString curSt = mkDir(tmp, "verilog-toolbox-st-222");
  const QString oldTop = mkDir(tmp, "verilog-toolbox-top-333");
  const QString oldTb = mkDir(tmp, "verilog_toolbox_tb_444");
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
  const QString stCur = mkDir(tmp, "verilog-toolbox-st-777");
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
