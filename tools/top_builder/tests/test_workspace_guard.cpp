#include <gtest/gtest.h>
#include "../../../shared/WorkspaceState.h"

TEST(WorkspaceGuard, OversizedFileIsRejected) {
  toolbox::WorkspaceState out;
  QString error;
  const QByteArray huge(toolbox::kMaxWorkspaceBytes + 1, ' ');
  EXPECT_FALSE(toolbox::workspaceFromJson(huge, out, error));
  EXPECT_TRUE(error.contains(QStringLiteral("너무 큽니다")));
}

TEST(WorkspaceGuard, DeeplyNestedJsonIsRejectedWithoutCrash) {
  const QByteArray deep =
      QByteArray(1500, '[') + QByteArray("1") + QByteArray(1500, ']');
  toolbox::WorkspaceState out;
  QString error;
  EXPECT_FALSE(toolbox::workspaceFromJson(deep, out, error));
  EXPECT_TRUE(error.contains(QStringLiteral("JSON을 읽을 수 없습니다")));
}

TEST(WorkspaceGuard, InvalidUtf8IsRejected) {
  const QByteArray bad =
      QByteArray("{\"version\":1,\"topBuilder\":{\"topName\":\"a\xff") +
      QByteArray("b\"}}");
  toolbox::WorkspaceState out;
  QString error;
  EXPECT_FALSE(toolbox::workspaceFromJson(bad, out, error));
  EXPECT_TRUE(error.contains(QStringLiteral("JSON을 읽을 수 없습니다")));
}

TEST(WorkspaceGuard, ControlAndBidiCharsInValuesAreRejected) {
  toolbox::WorkspaceState out;
  QString error;
  const QByteArray nul =
      QByteArray("{\"version\":1,\"topBuilder\":{\"topName\":\"to\\u0000p\"}}");
  EXPECT_FALSE(toolbox::workspaceFromJson(nul, out, error));
  EXPECT_TRUE(error.contains(QStringLiteral("제어문자")));
  error.clear();
  const QByteArray rlo =
      QByteArray("{\"version\":1,\"portExtractor\":"
                 "{\"inputPath\":\"a\\u202eb\"}}");
  EXPECT_FALSE(toolbox::workspaceFromJson(rlo, out, error));
  EXPECT_TRUE(error.contains(QStringLiteral("제어문자")));
}

TEST(WorkspaceGuard, DuplicateKeysLastValueWins) {
  toolbox::WorkspaceState out;
  QString error;
  EXPECT_TRUE(toolbox::workspaceFromJson(
      QByteArray("{\"version\":2,\"version\":1}"), out, error));
  EXPECT_FALSE(toolbox::workspaceFromJson(
      QByteArray("{\"version\":1,\"version\":2}"), out, error));
  EXPECT_TRUE(error.contains(QStringLiteral("버전")));
}

TEST(WorkspaceGuard, ArrayOrObjectInStringFieldsFallsBackToDefault) {
  toolbox::WorkspaceState out;
  QString error;
  const QByteArray odd =
      QByteArray("{\"version\":1,\"topBuilder\":{\"topName\":[1,2,3],"
                 "\"folderPath\":{\"a\":1}},\"apbReg\":{\"moduleName\":[]}}");
  ASSERT_TRUE(toolbox::workspaceFromJson(odd, out, error));
  EXPECT_EQ(out.topName, QString("top"));
  EXPECT_TRUE(out.topFolder.isEmpty());
  EXPECT_EQ(out.apbModuleName, QString("apb_reg_map"));
}
