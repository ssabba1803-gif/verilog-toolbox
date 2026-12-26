#include <gtest/gtest.h>
#include "test_portdiff_util.h"

using pdtest::hasChange;
using pdtest::mkModule;
using pdtest::mkPort;

namespace {
vpe::PortInfo mkExprPort(const std::string& name, const std::string& expr) {
  vpe::PortInfo p = mkPort(name, "input", 0);
  p.widthKnown = false;
  p.widthExpr = expr;
  p.parseStatus = "unknown";
  return p;
}
}  // namespace

TEST(PortDiffR3, WhitespaceOnlyWidthExprIsNotAChange) {
  const vpe::ModuleInfo oldM =
      mkModule("top", {mkExprPort("bus", "[WIDTH & 1 : 0]")});
  const vpe::ModuleInfo newM =
      mkModule("top", {mkExprPort("bus", "[WIDTH&1:0]")});
  const vpe::PortDiffResult d = vpe::diffModulePorts(oldM, newM);
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.summary.total(), 0) << vpe::encodeDiffTsv(d);
}

TEST(PortDiffR3, DifferentWidthExprIsStillReported) {
  const vpe::ModuleInfo oldM =
      mkModule("top", {mkExprPort("bus", "[WIDTH&1:0]")});
  const vpe::ModuleInfo newM =
      mkModule("top", {mkExprPort("bus", "[WIDTH&3:0]")});
  const vpe::PortDiffResult d = vpe::diffModulePorts(oldM, newM);
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.summary.widthChanged, 1);
  EXPECT_TRUE(hasChange(d, vpe::ChangeKind::WidthChanged, "bus",
                        "[WIDTH&1:0]", "[WIDTH&3:0]"));
}

TEST(PortDiffR3, PortOrderOnlyChangeIsNotAChange) {
  const vpe::ModuleInfo oldM = mkModule(
      "top", {mkPort("clk", "input", 1), mkPort("din", "input", 8),
              mkPort("dout", "output", 8)});
  const vpe::ModuleInfo newM = mkModule(
      "top", {mkPort("dout", "output", 8), mkPort("clk", "input", 1),
              mkPort("din", "input", 8)});
  const vpe::PortDiffResult d = vpe::diffModulePorts(oldM, newM);
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.summary.total(), 0);
}

TEST(PortDiffR3, EmptyModulesCompareSafely) {
  const vpe::ModuleInfo empty = mkModule("top", {});
  const vpe::PortDiffResult both = vpe::diffModulePorts(empty, empty);
  ASSERT_TRUE(both.ok);
  EXPECT_EQ(both.summary.total(), 0);
  EXPECT_EQ(both.oldPortCount, 0);
  EXPECT_EQ(both.newPortCount, 0);
  const vpe::ModuleInfo one = mkModule("top", {mkPort("a", "input", 1)});
  const vpe::PortDiffResult added = vpe::diffModulePorts(empty, one);
  ASSERT_TRUE(added.ok);
  EXPECT_EQ(added.summary.added, 1);
  const vpe::PortDiffResult removed = vpe::diffModulePorts(one, empty);
  ASSERT_TRUE(removed.ok);
  EXPECT_EQ(removed.summary.removed, 1);
  EXPECT_EQ(removed.changes[0].before, std::string("input / 1"));
}
