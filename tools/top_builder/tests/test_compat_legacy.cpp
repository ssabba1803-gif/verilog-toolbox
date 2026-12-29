#include <gtest/gtest.h>
#include <QString>
#include "builder/TopBuilder.h"
#include "test_util.h"

TEST(CompatLegacy, ReadsSixColumnWorkbookAndIgnoresExtraColumn) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/six_col";
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok);
  EXPECT_EQ(res.modules.size(), 2);
  EXPECT_TRUE(testutil::hasCode(res.code, ".mode (4'hF)"));
  EXPECT_TRUE(testutil::hasCode(res.code, ".nc_o (/*NC*/)"));
#endif
}
