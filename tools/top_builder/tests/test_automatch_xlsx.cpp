#include <gtest/gtest.h>
#include "builder/TopBuilder.h"
#include "test_util.h"

namespace {
QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(AutoMatchXlsx, BlankRowsFailWithoutAutoMatch) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("automatch"), "top");
  EXPECT_FALSE(res.ok);
  EXPECT_FALSE(res.autoMatchRun);
  EXPECT_TRUE(testutil::hasErrorContaining(
      res.errors, "Top Net Name이 비어 있습니다"));
#endif
}

TEST(AutoMatchXlsx, AutoMatchBuildsValidTop) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("automatch"), "top", true);
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok);
  EXPECT_TRUE(res.autoMatchRun);
  EXPECT_EQ(res.autoMatched, 4);
  EXPECT_EQ(res.autoUnresolved, 0);
  EXPECT_TRUE(res.code.contains("input  [7:0] din,\n"));
  EXPECT_TRUE(res.code.contains("output [7:0] dout\n"));
  EXPECT_TRUE(res.code.contains("wire [7:0] mid;\n"));
  EXPECT_TRUE(res.code.contains(".flag ()\n"));
  EXPECT_TRUE(res.code.contains(".mode (4'hF)\n"));
#endif
}

TEST(AutoMatchXlsx, AmbiguousRowsStayBlankWithErrors) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("automatch_ambig"), "top", true);
  EXPECT_FALSE(res.ok);
  EXPECT_EQ(res.autoMatched, 2);
  EXPECT_EQ(res.autoUnresolved, 2);
  bool note = false;
  for (const QString& n : res.autoNotes) {
    if (n.contains("Bit Depth")) { note = true; }
  }
  EXPECT_TRUE(note);
  EXPECT_EQ(res.errors.size(), 2);
  EXPECT_TRUE(testutil::hasErrorContaining(
      res.errors, "Top Net Name이 비어 있습니다"));
#endif
}
