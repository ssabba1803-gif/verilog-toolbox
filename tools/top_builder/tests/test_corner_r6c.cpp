#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "io/EditedWorkbook.h"
#include "test_util.h"

namespace {
[[maybe_unused]] QString r6Fixture(const char* dir) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + dir;
}
[[maybe_unused]] top::FileRowEdits oneRow(int row, const char* net,
                                          const char* type) {
  top::FileRowEdits e;
  e.insert(row, top::RowEdit{net, type, QString(), QString()});
  return e;
}
}  // namespace

TEST(TopCornerR6C, ExistingBakKeptAndStampedBackupAdded) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = tmp.path() + "/case";
  QDir().mkpath(dir);
  const QString src = dir + "/su1_r6m.xlsx";
  ASSERT_TRUE(QFile::copy(r6Fixture("r6_edit") + "/su1_r6m.xlsx", src));
  QFile f(src);
  ASSERT_TRUE(f.open(QIODevice::ReadOnly));
  const QByteArray original = f.readAll();
  f.close();
  // 기존 .bak은 지우지 않고 시각이 붙은 백업을 추가한다.
  const QString oldBak = src + ".bak";
  QFile old(oldBak);
  ASSERT_TRUE(old.open(QIODevice::WriteOnly));
  old.write("first-original");
  old.close();
  QString bak, err;
  const bool ok = top::saveEditedWorkbook(
      src, src, oneRow(4, "dout", "output"), true, bak, err);
  EXPECT_TRUE(ok) << err.toStdString();
  EXPECT_NE(bak, oldBak);
  EXPECT_TRUE(bak.startsWith(oldBak + "_")) << bak.toStdString();
  EXPECT_TRUE(QFileInfo::exists(oldBak));
  ASSERT_TRUE(old.open(QIODevice::ReadOnly));
  EXPECT_EQ(old.readAll(), QByteArray("first-original"));
  old.close();
  QFile stamped(bak);
  ASSERT_TRUE(stamped.open(QIODevice::ReadOnly));
  EXPECT_EQ(stamped.readAll(), original);
  stamped.close();
  const QStringList leftovers =
      QDir(dir).entryList({"top_edit_*", "*.tmp_*"}, QDir::Files);
  EXPECT_TRUE(leftovers.isEmpty());
#endif
}

TEST(TopCornerR6C, KoreanOnlySheetIsClearErrorAndBadRowsRejected) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = tmp.path() + "/kr";
  QDir().mkpath(dir);
  const QString src = dir + "/su1_r6k.xlsx";
  ASSERT_TRUE(QFile::copy(r6Fixture("r6_korean") + "/su1_r6k.xlsx", src));
  const top::BuildResult r = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(r.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(r.errors, "Ports 시트"));
  QString bak, err;
  EXPECT_FALSE(top::saveEditedWorkbook(
      src, src, oneRow(2, "dout", "output"), true, bak, err));
  EXPECT_TRUE(err.contains("Ports 시트")) << err.toStdString();
  const QString okDir = tmp.path() + "/badrow";
  QDir().mkpath(okDir);
  const QString okSrc = okDir + "/su1_r6m.xlsx";
  ASSERT_TRUE(QFile::copy(r6Fixture("r6_edit") + "/su1_r6m.xlsx", okSrc));
  EXPECT_FALSE(top::saveEditedWorkbook(
      okSrc, okSrc, oneRow(1, "dout", "output"), true, bak, err));
  EXPECT_TRUE(err.contains("행 번호")) << err.toStdString();
  EXPECT_FALSE(top::saveEditedWorkbook(
      okSrc, okSrc, oneRow(20001, "dout", "output"), true, bak, err));
  EXPECT_TRUE(err.contains("행 번호")) << err.toStdString();
#endif
}
