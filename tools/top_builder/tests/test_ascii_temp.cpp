#include <gtest/gtest.h>
#include <QString>
#include "io/XlsxPathInternal.h"

// Windows 비ASCII 임시 폴더에서 ASCII 작업 폴더를 고르는 규칙 회귀 테스트.
TEST(TempBase, PickAsciiBasePrefersAsciiTempThenShortPath) {
  EXPECT_EQ(top::pathdetail::pickAsciiBase("C:/Temp", ""),
            QStringLiteral("C:/Temp"));
  const QString kor =
      QString::fromUtf8("C:/Users/서형솔/AppData/Local/Temp");
  EXPECT_TRUE(top::pathdetail::pickAsciiBase(kor, "").isEmpty());
  EXPECT_EQ(top::pathdetail::pickAsciiBase(kor, "C:/Users/SSABBA~1/Temp"),
            QStringLiteral("C:/Users/SSABBA~1/Temp"));
  // 짧은 경로도 비ASCII면 쓰지 않는다.
  EXPECT_TRUE(top::pathdetail::pickAsciiBase(kor, kor).isEmpty());
  EXPECT_TRUE(top::pathdetail::pickAsciiBase("", "").isEmpty());
}

TEST(TempBase, TemplateEndsWithNameAndRandomMarker) {
  const QString tpl = top::pathdetail::tempDirTemplate("top_l1");
  EXPECT_TRUE(tpl.endsWith(QStringLiteral("/vt_top_l1_XXXXXX")));
  EXPECT_FALSE(top::pathdetail::isAsciiText(QString::fromUtf8("한글")));
  EXPECT_TRUE(top::pathdetail::isAsciiText(QStringLiteral("/tmp/abc")));
}
