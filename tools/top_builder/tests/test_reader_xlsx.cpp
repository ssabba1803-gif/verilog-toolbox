#include <gtest/gtest.h>
#include "builder/TopBuilder.h"
#include "test_util.h"

namespace {
[[maybe_unused]] QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(ReaderXlsx, ReadsFiveColumnWorkbookAndBuildsTop) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res = top::buildFromFolder(fixture("basic"), "top");
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok);
  ASSERT_EQ(res.modules.size(), 3);
  EXPECT_EQ(res.modules.at(0).fileName, QString("su1_src.xlsx"));
  EXPECT_EQ(res.modules.at(1).fileName, QString("su2_dst.xlsx"));
  EXPECT_EQ(res.modules.at(2).fileName, QString("su10_mon.xlsx"));
  EXPECT_EQ(res.modules.at(2).instanceName, QString("su10_mon"));
  // su2가 su10보다 먼저 나와야 숫자 정렬이다.
  const int at2 = static_cast<int>(res.code.indexOf("su2_dst"));
  const int at10 = static_cast<int>(res.code.indexOf("su10_mon"));
  EXPECT_GT(at2, 0);
  EXPECT_GT(at10, at2);
  EXPECT_TRUE(res.code.contains("// Parameters used: WIDTH\n"));
  EXPECT_TRUE(res.code.contains("[WIDTH-1:0]"));
  EXPECT_TRUE(testutil::hasCode(res.code, ".de_mode (4'hF)"));
  EXPECT_TRUE(testutil::hasCode(res.code, ".flag (/*NC*/)"));
  EXPECT_TRUE(testutil::hasCode(res.code, ".nc_o (/*NC*/)"));
  EXPECT_EQ(res.portCount, 4);
  EXPECT_EQ(res.wireCount, 1);
#endif
}

TEST(ReaderXlsx, RejectsThreeColumnWorkbook) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("three_col"), "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(res.code.isEmpty());
  EXPECT_TRUE(testutil::hasErrorContaining(
      res.errors, "Top Net Name / Top Type 열이 없습니다"));
  bool named = false;
  for (const top::SourceError& e : res.errors) {
    if (e.file == "su1_old.xlsx") { named = true; }
  }
  EXPECT_TRUE(named);
#endif
}

TEST(ReaderXlsx, ReportsRowErrorsWithFileRowColumn) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("badrows"), "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 2, "inout"));
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 3, "Top Net Name이 비어"));
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 4, "Top Type이 비어"));
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 5, "Top Type"));
  bool hasColumn = false;
  for (const top::SourceError& e : res.errors) {
    if (e.file == "su1_bad.xlsx" && !e.column.isEmpty()) {
      hasColumn = true;
    }
  }
  EXPECT_TRUE(hasColumn);
#endif
}
