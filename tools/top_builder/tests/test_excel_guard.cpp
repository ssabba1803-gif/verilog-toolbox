#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "io/EditedWorkbook.h"

namespace {
[[maybe_unused]] QString fixtureFile() {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/check/su1_edit.xlsx";
}
[[maybe_unused]] QString copyCheckDir(const QString& base) {
  QDir().mkpath(base);
  QFile::copy(fixtureFile(), base + "/su1_edit.xlsx");
  return base;
}
[[maybe_unused]] top::FileRowEdits fixRow3() {
  top::FileRowEdits e;
  e.insert(4, top::RowEdit{"dout", "output", QString(), QString()});
  return e;
}
const auto kRead = QFileDevice::ReadOwner | QFileDevice::ReadGroup |
                   QFileDevice::ReadOther;
const auto kRw = QFileDevice::ReadOwner | QFileDevice::WriteOwner;
const auto kRx = kRead | QFileDevice::ExeOwner;
const auto kRwx = kRx | QFileDevice::WriteOwner;
}  // namespace

TEST(ExcelSaveGuard, RejectsBadPathsAndPermissions) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = copyCheckDir(tmp.path() + "/case");
  const QString src = dir + "/su1_edit.xlsx";
  QString backup, err;
  EXPECT_FALSE(top::saveEditedWorkbook(src, "", fixRow3(), true, backup,
                                       err));
  EXPECT_TRUE(err.contains("비어"));
  const QString longPath =
      tmp.path() + "/" + QString(250, 'a') + ".xlsx";
  EXPECT_FALSE(top::saveEditedWorkbook(src, longPath, fixRow3(), true,
                                       backup, err));
  EXPECT_TRUE(err.contains("260"));
  EXPECT_FALSE(top::saveEditedWorkbook(
      src, tmp.path() + "/nope/x.xlsx", fixRow3(), true, backup, err));
  EXPECT_TRUE(err.contains("폴더"));
  QFile::setPermissions(src, kRead);
  EXPECT_FALSE(top::saveEditedWorkbook(src, src, fixRow3(), true, backup,
                                       err));
  EXPECT_TRUE(err.contains("읽기 전용"));
  QFile::setPermissions(src, kRw);
#ifndef Q_OS_WIN
  const QString roDir = copyCheckDir(tmp.path() + "/ro");
  const QString roFile = roDir + "/su1_edit.xlsx";
  QFile::setPermissions(roDir, kRx);
  const bool roRejected =
      !top::saveEditedWorkbook(roFile, roFile, fixRow3(), true, backup, err);
  const bool hasPermMsg = err.contains("권한");
  QFile::setPermissions(roDir, kRwx);
  EXPECT_TRUE(roRejected);
  EXPECT_TRUE(hasPermMsg);
#endif
#endif
}

TEST(ExcelSaveGuard, HandlesNonAsciiSpacePath) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = tmp.path() + "/한글 폴더 이름";
  QDir().mkpath(dir);
  const QString src = dir + "/su1_edit.xlsx";
  ASSERT_TRUE(QFile::copy(fixtureFile(), src));
  QString backup, err;
  ASSERT_TRUE(top::saveEditedWorkbook(src, src, fixRow3(), true, backup, err))
      << err.toStdString();
  EXPECT_TRUE(QFileInfo::exists(src + ".bak"));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_EQ(res.sources.at(0).rows.at(2).topNet, QString("dout"));
  EXPECT_EQ(res.sources.at(0).rows.at(2).topType, QString("output"));
#endif
}
