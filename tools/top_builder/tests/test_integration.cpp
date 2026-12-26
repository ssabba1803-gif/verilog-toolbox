#include <gtest/gtest.h>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "test_util.h"

namespace {
QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(Integration, BasicFolderBuildsAndRenamesTop) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res = top::buildFromFolder(fixture("basic"), "top");
  ASSERT_TRUE(res.ok) << res.errors.first().toText().toStdString();
  EXPECT_TRUE(res.errors.isEmpty());
  EXPECT_NE(res.code.find("module top (\n"), std::string::npos);
  EXPECT_NE(res.code.find("endmodule\n"), std::string::npos);
  QString code, err;
  ASSERT_TRUE(top::regenerateTop(res, "top_wrap", code, err));
  EXPECT_NE(code.find("// Top module: top_wrap\n"), std::string::npos);
  EXPECT_NE(code.find("module top_wrap (\n"), std::string::npos);
  EXPECT_EQ(code.find("module top ("), std::string::npos);
  EXPECT_FALSE(top::regenerateTop(res, "2bad", code, err));
  EXPECT_FALSE(err.isEmpty());
#endif
}

TEST(Integration, EmptyFolderFailsClearly) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const top::BuildResult res = top::buildFromFolder(dir.path(), "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(res.files.isEmpty());
  QString code, err;
  EXPECT_FALSE(top::regenerateTop(res, "top", code, err));
  EXPECT_FALSE(err.isEmpty());
}
