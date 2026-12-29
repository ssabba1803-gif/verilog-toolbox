#include <gtest/gtest.h>
#include "builder/TopBuilder.h"
#include "test_util.h"

namespace {
[[maybe_unused]] QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(AttackXlsx, SpacesCaseBlankRowAndCachedFormulaPass) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("attack_cells"), "top");
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok);
  ASSERT_EQ(res.modules.size(), 1);
  EXPECT_EQ(res.modules.at(0).rows.size(), 4);  // 빈 행(5행)은 건너뛴다
  EXPECT_TRUE(testutil::hasCode(res.code, "  input  [7:0] din,"));
  EXPECT_TRUE(testutil::hasCode(res.code, "  input  [7:0] en,"));
  EXPECT_TRUE(testutil::hasCode(res.code, "  input  [7:0] mode"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, "  output [7:0] dout"));
  EXPECT_EQ(res.portCount, 4);
  EXPECT_EQ(res.wireCount, 0);
#endif
}

TEST(AttackXlsx, HostileRowsReportedWithRowAndColumn) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res =
      top::buildFromFolder(fixture("attack_errors"), "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(res.code.isEmpty());
  for (int row : {2, 3, 4, 5, 10, 11, 12, 13}) {
    EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, row, "Bit Depth"))
        << row;
  }
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 6, "inout"));
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 7, "Top Net Name"));
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 8, "NC/상수"));
  EXPECT_TRUE(testutil::hasErrorAtRow(res.errors, 9, "NC/상수"));
#endif
}
