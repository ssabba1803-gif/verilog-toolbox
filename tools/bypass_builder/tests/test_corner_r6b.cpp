#include <gtest/gtest.h>
#include <QString>
#include "api/BypassBuilder.h"

namespace {
QString r6Fixture(const char* name) {
  return QString::fromUtf8(BP_FIXTURE_DIR) + "/r6_edit/" + name;
}
}  // namespace

TEST(BypassCornerR6B, MessyCaseSpaceAndKoreanFirstSheet) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(r6Fixture("r6_messy.xlsx"), res))
      << res.errorText().toStdString();
  EXPECT_EQ(res.moduleName, QString("r6_messy"));
  EXPECT_EQ(res.inputCount, 4);
  EXPECT_EQ(res.outputCount, 7);
  EXPECT_EQ(res.directCount, 1);
  EXPECT_TRUE(res.code.contains("  input [7:0] din,"));
  EXPECT_TRUE(res.code.contains("  assign dout = din;"));
  EXPECT_TRUE(res.code.contains("  assign pready = 1'b1;"));
  EXPECT_TRUE(res.code.contains("  assign mval = 4'b1010;"));
  EXPECT_TRUE(res.code.contains("  assign hexv = 8'hFF;"));
  EXPECT_TRUE(res.code.contains("  assign decv = 8'h2A;"));
}

TEST(BypassCornerR6B, FormulaSpecRejectedWithoutEmittingCode) {
  bypass::BypassResult res;
  EXPECT_FALSE(bypass::buildFromExcel(r6Fixture("r6_formula.xlsx"), res));
  EXPECT_TRUE(res.code.isEmpty());
  bool found = false;
  for (const bypass::SourceError& e : res.errors) {
    if (e.cause.contains("상수") || e.cause.contains("Bypass")) {
      found = true;
    }
  }
  EXPECT_TRUE(found) << res.errorText().toStdString();
  EXPECT_EQ(res.code.indexOf("CMD"), -1);
}
