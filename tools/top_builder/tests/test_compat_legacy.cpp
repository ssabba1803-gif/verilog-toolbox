#include <gtest/gtest.h>
#include <QString>
#include "WorkspaceState.h"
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
  EXPECT_TRUE(res.code.contains(".mode (4'hF)"));
  EXPECT_TRUE(res.code.contains(".nc_o ()"));
#endif
}

TEST(CompatLegacy, OldWorkspaceJsonWithBypassKeyLoadsSafely) {
  // 예전 작업 .json에 남아 있을 수 있는 bypass 키는 무시하고 정상 로드한다.
  const QByteArray old =
      "{\"version\":1,\"topBuilder\":{\"instances\":["
      "{\"file\":\"su1_a.xlsx\",\"count\":2,\"names\":[\"a0\",\"a1\"],"
      "\"autoNumber\":true,\"shareClockReset\":false,\"bypass\":true}]}}";
  toolbox::WorkspaceState out;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(old, out, error))
      << error.toStdString();
  ASSERT_EQ(out.topInstances.size(), 1);
  EXPECT_EQ(out.topInstances.first().file, QString("su1_a.xlsx"));
  EXPECT_EQ(out.topInstances.first().count, 2);
  EXPECT_TRUE(out.topInstances.first().autoNumber);
  EXPECT_FALSE(out.topInstances.first().shareClockReset);
  const QByteArray back = toolbox::workspaceToJson(out);
  EXPECT_FALSE(back.contains("bypass"));
}
