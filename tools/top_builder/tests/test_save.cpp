#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "io/SafeSave.h"

namespace {
QList<QString> listNames(const QString& dirPath) {
  return QDir(dirPath).entryList(QDir::Files);
}

bool hasTempLeftover(const QString& dirPath) {
  const QList<QString> names = listNames(dirPath);
  for (const QString& name : names) {
    if (name.startsWith(".topbuilder_")) { return true; }
  }
  return false;
}
}  // namespace

TEST(SafeSave, WritesNewFileWithoutTempLeftover) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = QDir(dir.path()).filePath("top.v");
  QString err;
  ASSERT_TRUE(top::saveTextFileSafely(path, "module top;\nendmodule\n", err))
      << err.toStdString();
  QFile f(path);
  ASSERT_TRUE(f.open(QIODevice::ReadOnly));
  EXPECT_EQ(f.readAll(), QByteArray("module top;\nendmodule\n"));
  f.close();
  EXPECT_FALSE(hasTempLeftover(dir.path()));
}

TEST(SafeSave, ReplacesExistingFile) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = QDir(dir.path()).filePath("top.v");
  QString err;
  ASSERT_TRUE(top::saveTextFileSafely(path, "old", err));
  ASSERT_TRUE(top::saveTextFileSafely(path, "new content", err));
  QFile f(path);
  ASSERT_TRUE(f.open(QIODevice::ReadOnly));
  EXPECT_EQ(f.readAll(), QByteArray("new content"));
  f.close();
  EXPECT_FALSE(hasTempLeftover(dir.path()));
}

TEST(SafeSave, RejectsBadPathsClearly) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  QString err;
  EXPECT_FALSE(top::saveTextFileSafely("", "x", err));
  EXPECT_FALSE(err.isEmpty());
  const QString missing =
      QDir(dir.path()).filePath("no_such_folder/top.v");
  EXPECT_FALSE(top::saveTextFileSafely(missing, "x", err));
  EXPECT_NE(err.find("폴더"), std::string::npos);
  const QString longPath = QDir(dir.path()).filePath(QString(250, 'a') + ".v");
  EXPECT_FALSE(top::saveTextFileSafely(longPath, "x", err));
  EXPECT_NE(err.find("260"), std::string::npos);
}
