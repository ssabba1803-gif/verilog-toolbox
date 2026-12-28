#include <gtest/gtest.h>
#include <QString>
#include "parser/AddressMapReader.h"
#include "types/MapDocument.h"

namespace {
[[maybe_unused]] QString fixture(const char* name) {
  return QStringLiteral(APB_FIXTURE_DIR "/") + QLatin1String(name);
}
}  // namespace

TEST(SheetReaderR5, ReadsDenseConnectionSheetUpToCap) {
#ifndef APB_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  apb::MapDocument doc;
  QString error;
  ASSERT_TRUE(apb::AddressMapReader::read(
      fixture("dense_conn_10000.xlsx"), doc, error)) << error.toStdString();
  EXPECT_TRUE(doc.errors.isEmpty());
  ASSERT_EQ(doc.rows.size(), 512);
  EXPECT_EQ(doc.rows[0].bitSignal, QStringLiteral("[7:0] regA"));
  ASSERT_EQ(doc.conns.size(), 9999);
  EXPECT_EQ(doc.conns[0].excelRow, 2);
  EXPECT_EQ(doc.conns[0].name, QStringLiteral("sig"));
  EXPECT_EQ(doc.conns[0].rangeText, QStringLiteral("7:0"));
  EXPECT_EQ(doc.conns[0].directionText, QStringLiteral("input"));
  EXPECT_EQ(doc.conns[9998].excelRow, 10000);
  EXPECT_EQ(doc.conns[9998].name, QStringLiteral("lastSig"));
  EXPECT_EQ(doc.conns[9998].rangeText, QStringLiteral("15:8"));
  EXPECT_EQ(doc.conns[9998].directionText, QStringLiteral("output"));
#endif
}

TEST(SheetReaderR5, AddressTemplateAndExtraRows) {
#ifndef APB_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  apb::MapDocument doc;
  QString error;
  ASSERT_TRUE(apb::AddressMapReader::read(
      fixture("addr_extra_rows.xlsx"), doc, error)) << error.toStdString();
  ASSERT_EQ(doc.rows.size(), 512);
  EXPECT_EQ(doc.rows[0].bitSignal, QStringLiteral("[7:0] regA"));
  EXPECT_TRUE(doc.rows[0].used);
  EXPECT_EQ(doc.rows[511].bitSignal, QStringLiteral("[7:0] topreg"));
  EXPECT_EQ(doc.rows[511].initialText, QStringLiteral("255"));
  EXPECT_EQ(doc.rows[511].readOnlyText, QStringLiteral("O"));
  ASSERT_EQ(doc.conns.size(), 1);
  EXPECT_EQ(doc.conns[0].name, QStringLiteral("regA"));
  ASSERT_EQ(doc.errors.size(), 2);
  EXPECT_TRUE(doc.errors[0].cause.contains(QStringLiteral("600행")))
      << doc.errors[0].cause.toStdString();
  EXPECT_EQ(doc.errors[0].cell, QStringLiteral("B600"));
  EXPECT_TRUE(doc.errors[1].cause.contains(QStringLiteral("10000행")))
      << doc.errors[1].cause.toStdString();
  EXPECT_EQ(doc.errors[1].cell, QStringLiteral("B10000"));
#endif
}
