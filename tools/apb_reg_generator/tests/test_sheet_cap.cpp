#include <gtest/gtest.h>
#include <QString>
#include "parser/AddressMapReader.h"
#include "types/MapDocument.h"

TEST(SheetCap, RowsBeyondTenThousandAreReportedNotDropped) {
#ifndef APB_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString path = QStringLiteral(APB_FIXTURE_DIR "/rowcap.xlsx");
  apb::MapDocument doc;
  QString error;
  ASSERT_TRUE(apb::AddressMapReader::read(path, doc, error))
      << error.toStdString();
  int addressErr = 0;
  int connErr = 0;
  for (const apb::ValidationError& err : doc.errors) {
    if (!err.cause.contains(QStringLiteral("10000행"))) { continue; }
    if (err.sheet == QLatin1String("Address Map")) { ++addressErr; }
    if (err.sheet == QLatin1String("Signal Connection")) { ++connErr; }
  }
  EXPECT_EQ(addressErr, 1);
  EXPECT_EQ(connErr, 1);
#endif
}
