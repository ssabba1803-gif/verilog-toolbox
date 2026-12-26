#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "parser/FolderScan.h"
#include "parser/TopNameRule.h"
#include "validator/NetValidator.h"
#include "test_util.h"

namespace {
void touch(const QString& dirPath, const QString& name) {
  QFile f(QDir(dirPath).filePath(name));
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("x");
}
}  // namespace

TEST(AttackNames, ZeroPaddedIndexCollidesWithPlainIndex) {
  int i1 = -1;
  int i2 = -1;
  QString m1;
  QString m2;
  ASSERT_TRUE(top::parseModuleFileName("su01_fifo.xlsx", i1, m1));
  ASSERT_TRUE(top::parseModuleFileName("su1_fifo.xlsx", i2, m2));
  EXPECT_EQ(i1, 1);
  EXPECT_EQ(i2, 1);
  EXPECT_EQ(top::instanceNameFor(i1, m1), top::instanceNameFor(i2, m2));
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  touch(dir.path(), "su01_fifo.xlsx");
  touch(dir.path(), "su1_fifo.xlsx");
  const top::ScanResult scan = top::scanFolder(dir.path());
  EXPECT_FALSE(scan.errors.isEmpty());
  EXPECT_TRUE(scan.errors.first().cause.contains("중복"));
}

TEST(AttackNames, NetNameEqualsInstanceNameIsError) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> a = {
      testutil::makeRow(2, "input", "8", "d", "u_su1_m1", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", a, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 2, "인스턴스 이름"));
}

TEST(AttackNames, TopNameClashesWithNetsInstancesSubmodules) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r = {
      testutil::makeRow(2, "input", "8", "d", "din", "input"),
      testutil::makeRow(3, "output", "8", "q", "dout", "output")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "fifo", r, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty());
  top::BuildResult parsed;
  parsed.modules = mods;
  parsed.nets = chk.nets;
  parsed.params = chk.params;
  QString code;
  QString err;
  EXPECT_FALSE(top::regenerateTop(parsed, "din", code, err));
  EXPECT_TRUE(err.contains("Top Net Name"));
  EXPECT_FALSE(top::regenerateTop(parsed, "u_su1_fifo", code, err));
  EXPECT_TRUE(err.contains("인스턴스 이름"));
  EXPECT_FALSE(top::regenerateTop(parsed, "fifo", code, err));
  EXPECT_TRUE(err.contains("서브모듈 이름"));
  ASSERT_TRUE(top::regenerateTop(parsed, "top_wrap", code, err));
}
