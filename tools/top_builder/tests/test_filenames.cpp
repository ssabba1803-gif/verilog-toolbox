#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "parser/FileNameRule.h"
#include "parser/FolderScan.h"
#include "parser/TopNameRule.h"

namespace {
void touch(const QString& dirPath, const QString& name) {
  QFile f(QDir(dirPath).filePath(name));
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("x");
}
}  // namespace

TEST(FileNameRule, ParsesIndexAndModule) {
  int index = -1;
  QString module;
  ASSERT_TRUE(top::parseModuleFileName("su1_uart.xlsx", index, module));
  EXPECT_EQ(index, 1);
  EXPECT_EQ(module, "uart");
  ASSERT_TRUE(top::parseModuleFileName("su10_uart_ctrl.xlsx", index, module));
  EXPECT_EQ(index, 10);
  EXPECT_EQ(module, "uart_ctrl");
  ASSERT_TRUE(top::parseModuleFileName("su2_m.XLSX", index, module));
  EXPECT_EQ(index, 2);
  EXPECT_EQ(module, "m");
  EXPECT_FALSE(top::parseModuleFileName("util.xlsx", index, module));
  EXPECT_FALSE(top::parseModuleFileName("su_x.xlsx", index, module));
  EXPECT_FALSE(top::parseModuleFileName("su1_.xlsx", index, module));
  EXPECT_FALSE(top::parseModuleFileName("su1_uart.txt", index, module));
}

TEST(FileNameRule, InstanceNameUsesIndexAndModule) {
  EXPECT_EQ(top::instanceNameFor(1, "uart"), QString("u_su1_uart"));
  EXPECT_EQ(top::instanceNameFor(10, "m"), QString("u_su10_m"));
}

TEST(TopNameRule, ValidatesIdentifiers) {
  EXPECT_TRUE(top::topModuleNameError("top").isEmpty());
  EXPECT_TRUE(top::topModuleNameError("top_wrap2").isEmpty());
  EXPECT_FALSE(top::topModuleNameError("").isEmpty());
  EXPECT_FALSE(top::topModuleNameError("2bad").isEmpty());
  EXPECT_FALSE(top::topModuleNameError("a-b").isEmpty());
  EXPECT_FALSE(top::topModuleNameError("module").isEmpty());
  EXPECT_FALSE(top::moduleTypeNameError("a.b").isEmpty());
  EXPECT_TRUE(top::moduleTypeNameError("leaf").isEmpty());
}

TEST(FolderScan, SortsByNumberAndFlagsUnrecognized) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  touch(dir.path(), "su10_b.xlsx");
  touch(dir.path(), "su2_c.xlsx");
  touch(dir.path(), "su1_a.xlsx");
  touch(dir.path(), "notes.xlsx");
  touch(dir.path(), "readme.txt");
  touch(dir.path(), "~$su1_a.xlsx");
  const top::ScanResult res = top::scanFolder(dir.path());
  ASSERT_EQ(res.files.size(), 4);
  EXPECT_EQ(res.files[0].fileName, QString("su1_a.xlsx"));
  EXPECT_EQ(res.files[1].fileName, QString("su2_c.xlsx"));
  EXPECT_EQ(res.files[2].fileName, QString("su10_b.xlsx"));
  EXPECT_EQ(res.files[3].fileName, QString("notes.xlsx"));
  EXPECT_TRUE(res.files[0].recognized);
  EXPECT_EQ(res.files[2].instanceName, QString("u_su10_b"));
  EXPECT_FALSE(res.files[3].recognized);
  EXPECT_TRUE(res.errors.isEmpty());
}

TEST(FolderScan, FlagsDuplicateIndex) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  touch(dir.path(), "su1_a.xlsx");
  touch(dir.path(), "su1_b.xlsx");
  const top::ScanResult res = top::scanFolder(dir.path());
  ASSERT_EQ(res.files.size(), 2);
  EXPECT_FALSE(res.errors.isEmpty());
  EXPECT_TRUE(res.errors.first().cause.contains("중복"));
}
