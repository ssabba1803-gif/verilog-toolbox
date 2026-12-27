#include <gtest/gtest.h>
#include <QString>
#include "api/BypassBuilder.h"
#include "lint_designs.h"
#include "lint_dump_util.h"

namespace {
bool dumpDesign(const QString& fileName, const bypass::Design& design) {
  bypass::BypassResult res;
  if (!bypass::buildFromDesign(design, res)) { return false; }
  return bypasstest::dumpBypass(fileName, res.code);
}
}  // namespace

TEST(LintDump, BypassFromSixColumnExcel) {
  EXPECT_TRUE(dumpDesign("fifo6_bypass", lintdesign::fifo6Design()));
}

TEST(LintDump, BypassFromVerilogWithParameters) {
  EXPECT_TRUE(dumpDesign("fifo_v_bypass", lintdesign::fifoVDesign()));
}

TEST(LintDump, BypassFromLegacy1995Verilog) {
  EXPECT_TRUE(dumpDesign("legacy1995_bypass", lintdesign::legacyDesign()));
}

TEST(LintDump, BypassWithParameterWidthExcel) {
  EXPECT_TRUE(dumpDesign("wparam_bypass", lintdesign::wparamDesign()));
}
