#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "io/EditedWorkbook.h"

TEST(ExcelSaveGuard, CopyFromReadOnlySourceIsAllowed) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString srcDir = tmp.path() + "/src";
  QDir().mkpath(srcDir);
  const QString src = srcDir + "/su1_edit.xlsx";
  ASSERT_TRUE(QFile::copy(
      QString::fromUtf8(TOP_FIXTURE_DIR) + "/check/su1_edit.xlsx", src));
  QFile::setPermissions(src, QFileDevice::ReadOwner | QFileDevice::ReadGroup |
                                 QFileDevice::ReadOther);
  top::FileRowEdits edits;
  edits.insert(4, top::RowEdit{"dout", "output", QString(), QString()});
  const QString dst = tmp.path() + "/copy.xlsx";
  QString backup, err;
  const bool ok = top::saveEditedWorkbook(src, dst, edits, false, backup, err);
  const bool errEmpty = err.isEmpty();
  QFile::setPermissions(src, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
  EXPECT_TRUE(ok) << err.toStdString();
  EXPECT_TRUE(errEmpty);
  EXPECT_TRUE(QFileInfo::exists(dst));
#endif
}
