#include <gtest/gtest.h>
#include "builder/TopBuilder.h"
#include "test_util.h"

TEST(TopRowCap, PortsSheetBeyondTwentyThousandRowsIsReported) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/rowcap";
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(res.errors, "20000행 상한"));
  EXPECT_TRUE(testutil::hasErrorContaining(res.errors, "20001행"));
  bool named = false;
  for (const top::SourceError& e : res.errors) {
    if (e.file == "su1_cap.xlsx") { named = true; }
  }
  EXPECT_TRUE(named);
#endif
}
