#include <gtest/gtest.h>
#include <QString>
#include "generator/TbGenerator.h"
#include "lint_dump_util.h"

namespace {

tb::TbPort mkPort(const QString& name, const QString& dir, int width = 1) {
  tb::TbPort p;
  p.name = name;
  p.direction = dir;
  p.width = width;
  p.widthKnown = true;
  return p;
}

tb::TbDesign lintDesign() {
  tb::TbDesign d;
  d.moduleName = "sample_dut";
  d.ports << mkPort("clk", "input") << mkPort("rst_n", "input")
          << mkPort("en", "input");
  tb::TbPort din = mkPort("din", "input");
  din.widthKnown = false;
  din.widthExpr = "WIDTH";
  tb::TbPort dout = mkPort("dout", "output");
  dout.widthKnown = false;
  dout.widthExpr = "WIDTH";
  d.ports << din << dout;
  d.addParametersFrom("WIDTH");
  return d;
}

}  // namespace

TEST(LintDump, TbWithClockResetAndWidthParameter) {
  const tb::TbDesign d = lintDesign();
  const tb::TbGenResult res = tb::TbGenerator::generate(d, tb::TbGenOptions());
  ASSERT_TRUE(res.ok) << res.error.toStdString();
  EXPECT_TRUE(tbgenlint::dumpModule("tb_sample_dut", res.code));
  EXPECT_TRUE(tbgenlint::dumpModule("sample_dut",
                                    tb::TbGenerator::buildStub(d)));
}

TEST(LintDump, TbWithoutClockOrReset) {
  tb::TbDesign d;
  d.moduleName = "simple_dut";
  d.ports << mkPort("a", "input") << mkPort("y", "output");
  const tb::TbGenResult res = tb::TbGenerator::generate(d, tb::TbGenOptions());
  ASSERT_TRUE(res.ok) << res.error.toStdString();
  EXPECT_TRUE(res.code.contains("reg tb_clk;"));
  EXPECT_TRUE(tbgenlint::dumpModule("tb_simple_dut", res.code));
  EXPECT_TRUE(tbgenlint::dumpModule("simple_dut",
                                    tb::TbGenerator::buildStub(d)));
}
