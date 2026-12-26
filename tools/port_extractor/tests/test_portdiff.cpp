#include <gtest/gtest.h>
#include "test_portdiff_util.h"

using pdtest::hasChange;
using pdtest::mkModule;
using pdtest::mkPort;

TEST(PortDiff, AddedRemovedWidthAndDirectionChange) {
  const vpe::ModuleInfo oldM = mkModule("top", {
      mkPort("clk", "input", 1), mkPort("din", "input", 8),
      mkPort("dout", "output", 4), mkPort("old_port", "output", 1)});
  const vpe::ModuleInfo newM = mkModule("top", {
      mkPort("clk", "input", 1), mkPort("din", "input", 16),
      mkPort("dout", "input", 4), mkPort("new_port", "output", 1)});
  const vpe::PortDiffResult d = vpe::diffModulePorts(oldM, newM);
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.summary.added, 1);
  EXPECT_EQ(d.summary.removed, 1);
  EXPECT_EQ(d.summary.widthChanged, 1);
  EXPECT_EQ(d.summary.directionChanged, 1);
  EXPECT_EQ(d.summary.total(), 4);
  for (const vpe::ChangeEntry& e : d.changes) {
    EXPECT_EQ(e.moduleName, std::string("top"));
  }
  EXPECT_TRUE(hasChange(d, vpe::ChangeKind::Added, "new_port", "", "1"));
  EXPECT_TRUE(hasChange(d, vpe::ChangeKind::Removed, "old_port",
                        "output / 1", ""));
  EXPECT_TRUE(hasChange(d, vpe::ChangeKind::WidthChanged, "din", "8", "16"));
  EXPECT_TRUE(hasChange(d, vpe::ChangeKind::DirectionChanged, "dout",
                        "output", "input"));
  const std::string tsv = vpe::encodeDiffTsv(d);
  EXPECT_NE(tsv.find("Mark\tKind\tModule\tPort\tBefore\tAfter"),
            std::string::npos);
  EXPECT_NE(tsv.find("+\t추가\ttop\tnew_port"), std::string::npos);
  EXPECT_NE(tsv.find("~\t폭 변경\ttop\tdin\t8\t16"), std::string::npos);
  const std::string html = vpe::encodeDiffHtml(d);
  EXPECT_NE(html.find("<table"), std::string::npos);
  EXPECT_NE(html.find("new_port"), std::string::npos);
  EXPECT_NE(html.find("Change"), std::string::npos);
}

TEST(PortDiff, IdenticalPortsProduceNoChanges) {
  const vpe::ModuleInfo m = mkModule("top", {
      mkPort("clk", "input", 1), mkPort("dout", "output", 8)});
  const vpe::PortDiffResult d = vpe::diffModulePorts(m, m);
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.summary.total(), 0);
  EXPECT_TRUE(d.changes.empty());
  const std::string tsv = vpe::encodeDiffTsv(d);
  EXPECT_EQ(tsv, "Mark\tKind\tModule\tPort\tBefore\tAfter\n");
}

TEST(PortDiff, ModuleRenamedMatchesPortsByName) {
  const vpe::ModuleInfo oldM = mkModule("top_v1", {
      mkPort("clk", "input", 1), mkPort("dout", "output", 8)});
  const vpe::ModuleInfo newM = mkModule("top_v2", {
      mkPort("clk", "input", 1), mkPort("dout", "output", 8)});
  const vpe::PortDiffResult d = vpe::diffModulePorts(oldM, newM);
  ASSERT_TRUE(d.ok);
  EXPECT_EQ(d.summary.total(), 0);
  EXPECT_EQ(d.oldModule, std::string("top_v1"));
  EXPECT_EQ(d.newModule, std::string("top_v2"));
}
