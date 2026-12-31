#include <gtest/gtest.h>
#include <QString>
#include "io/EditedWorkbookInternal.h"

// Windows 편집 저장 작업 폴더 선택(chooseWorkDir) 회귀 테스트.
TEST(EditWorkDir, PrefersAsciiTargetDir) {
  const QString dir = QStringLiteral("D:/proj/out");
  EXPECT_EQ(top::editdetail::chooseWorkDir(true, dir, "D:/LONG~1",
                                           "C:/Temp", true, false),
            dir);
}

TEST(EditWorkDir, UsesShortPathForUnicodeDir) {
  const QString dir = QString::fromUtf8("D:/작업/출력");
  EXPECT_EQ(top::editdetail::chooseWorkDir(false, dir, "D:/9F3A~1",
                                           "C:/Temp", true, true),
            QStringLiteral("D:/9F3A~1"));
}

TEST(EditWorkDir, UsesTempDirOnlyWhenSameVolumeAndUsable) {
  const QString dir = QString::fromUtf8("D:/작업/출력");
  EXPECT_EQ(top::editdetail::chooseWorkDir(false, dir, "", "D:/Temp", true,
                                           true),
            QStringLiteral("D:/Temp"));
  // 다른 볼륨(C:)의 임시 폴더로는 작업 사본을 만들지 않는다.
  EXPECT_TRUE(top::editdetail::chooseWorkDir(false, dir, "", "C:/Temp", true,
                                             false).isEmpty());
  // ASCII/CP949로 쓸 수 없는 임시 폴더도 거부한다.
  EXPECT_TRUE(top::editdetail::chooseWorkDir(false, dir, "", "D:/Temp", false,
                                             true).isEmpty());
}
