#include <gtest/gtest.h>
#include <QString>
#include "api/BypassBuilder.h"
#include "lint_dump_util.h"

namespace {
QString fixture(const char* name) {
  return QString::fromUtf8(BP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(LintDump, BypassFromSixColumnExcel) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(fixture("fifo6_bypass.xlsx"), res))
      << res.errorText().toStdString();
  EXPECT_TRUE(bypasstest::dumpBypass("fifo6_bypass", res.code));
}

TEST(LintDump, BypassFromVerilogWithParameters) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromVerilog(fixture("fifo_v.v"), res))
      << res.errorText().toStdString();
  EXPECT_TRUE(bypasstest::dumpBypass("fifo_v_bypass", res.code));
}

TEST(LintDump, BypassFromLegacy1995Verilog) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromVerilog(fixture("legacy1995.v"), res))
      << res.errorText().toStdString();
  EXPECT_TRUE(bypasstest::dumpBypass("legacy1995_bypass", res.code));
}

TEST(LintDump, BypassWithParameterWidthExcel) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(fixture("wparam_bypass.xlsx"), res))
      << res.errorText().toStdString();
  EXPECT_TRUE(bypasstest::dumpBypass("wparam_bypass", res.code));
}
