#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "parser/ReadablePath.h"

TEST(ReadablePath, RejectsEmptyMissingLongAndDirectory) {
  QString openPath, tempCopy, error;
  EXPECT_FALSE(apb::resolveApbReadablePath("", openPath, tempCopy, error));
  EXPECT_TRUE(error.contains("비어 있습니다"));
  EXPECT_FALSE(apb::resolveApbReadablePath("/no/such/map.xlsx", openPath,
                                           tempCopy, error));
  EXPECT_TRUE(error.contains("찾을 수 없습니다"));
  const QString longPath = "/" + QString(300, QChar('a')) + ".xlsx";
  EXPECT_FALSE(apb::resolveApbReadablePath(longPath, openPath, tempCopy,
                                           error));
  EXPECT_TRUE(error.contains("260자"));
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  EXPECT_FALSE(apb::resolveApbReadablePath(dir.path(), openPath, tempCopy,
                                           error));
  EXPECT_TRUE(error.contains("파일이 아닙니다"));
}

TEST(ReadablePath, AcceptsExistingFileUnchanged) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath("map.xlsx");
  QFile f(path);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("x");
  f.close();
  QString openPath, tempCopy, error;
  ASSERT_TRUE(apb::resolveApbReadablePath(path, openPath, tempCopy, error))
      << error.toStdString();
  EXPECT_EQ(openPath, path);
  EXPECT_TRUE(tempCopy.isEmpty());
  EXPECT_TRUE(error.isEmpty());
}
