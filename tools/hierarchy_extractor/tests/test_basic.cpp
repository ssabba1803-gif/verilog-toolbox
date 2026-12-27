#include "TestHarness.h"

HV_TEST(BasicHierarchy) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("basic_hier"));
  ctx.check(r.ok, "extract ok");
  ctx.check(r.selectedTop == "top", "auto selected top");
  ctx.check(r.topCandidates.size() == 1, "single top candidate");
  ctx.check(r.nodes.size() == 9, "9 hierarchy nodes");
  ctx.check(hvtest::hasNode(r, "top"), "top exists");
  ctx.check(hvtest::hasNode(r, "top.u_a0"), "u_a0 exists");
  ctx.check(hvtest::hasNode(r, "top.u_a1"), "u_a1 exists");
  ctx.check(hvtest::hasNode(r, "top.u_b0"), "u_b0 exists");
  ctx.check(hvtest::hasNode(r, "top.u_a0.u_leaf0"), "leaf0 exists");
  ctx.check(hvtest::hasNode(r, "top.u_a0.u_leaf1"), "leaf1 exists");
  ctx.check(hvtest::hasNode(r, "top.u_a1.u_leaf0"), "a1 leaf0 exists");
  ctx.check(hvtest::hasNode(r, "top.u_a1.u_leaf1"), "a1 leaf1 exists");
  ctx.check(hvtest::hasNode(r, "top.u_b0.u_leaf2"), "b0 leaf2 exists");
  const auto* top = hvtest::findNode(r, "top");
  ctx.check(top->depth == 0 && top->parent.empty(), "top root fields");
  ctx.check(top->portCount == 4 && top->childCount == 3, "top count");
  const auto* a0 = hvtest::findNode(r, "top.u_a0");
  ctx.check(a0->moduleName == "mid_a" && a0->sourceFile == "mid_a.sv",
            "a0 module file");
  ctx.check(a0->depth == 1 && a0->parent == "top", "a0 parent depth");
  ctx.check(a0->portCount == 4 && a0->childCount == 2, "a0 counts");
  const auto* b0 = hvtest::findNode(r, "top.u_b0");
  ctx.check(b0->moduleName == "mid_b" && b0->portCount == 3,
            "b0 module ports");
  const auto* leaf = hvtest::findNode(r, "top.u_b0.u_leaf2");
  ctx.check(leaf->depth == 2 && leaf->parent == "top.u_b0", "leaf pos");
  ctx.check(leaf->sourceFile == "leaf.sv" && leaf->portCount == 3,
            "leaf file ports");
  ctx.check(r.maxDepth == 2, "max depth 2");
  ctx.check(r.diagnostics.empty(), "no diagnostics");
  ctx.check(r.undefinedModules.empty(), "no undefined");
  ctx.check(r.unusedModules.empty(), "no unused modules");
  ctx.check(r.unconnected.empty(), "no unconnected files");
  ctx.check(r.usedFiles.size() == 4, "4 used files");
  const auto* node = hvtest::findNode(r, "top.u_a0.u_leaf0");
  ctx.check(node->childCount == 0, "leaf child count 0");
}

HV_TEST(InstArray) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("inst_array"));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  ctx.check(r.nodes.size() == 11, "11 nodes");
  const char* idx[4] = {"0", "1", "2", "3"};
  for (int i = 0; i < 4; i++) {
    const std::string p = std::string("top.u_ch[") + idx[i] + "]";
    ctx.check(hvtest::hasNode(r, p), "array node " + p);
    ctx.check(hvtest::hasNode(r, p + ".u_sub"), "array child " + p);
  }
  const auto* ch0 = hvtest::findNode(r, "top.u_ch[0]");
  ctx.check(ch0->moduleName == "channel", "array module");
  ctx.check(ch0->instanceName == "u_ch[0]", "array instance name");
  ctx.check(ch0->depth == 1 && ch0->parent == "top", "array parent");
  ctx.check(ch0->childCount == 1, "array child count");
  ctx.check(hvtest::hasNode(r, "top.u_single.u_sub"), "single child");
  const auto* top = hvtest::findNode(r, "top");
  ctx.check(top->childCount == 5, "top has 5 children");
  ctx.check(r.diagnostics.empty(), "no diagnostics");
  ctx.check(r.usedFiles.size() == 3, "3 used files");
}

HV_TEST(TopDirectOverride) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("basic_hier", "mid_a"));
  ctx.check(r.ok && r.selectedTop == "mid_a", "direct top selected");
  ctx.check(r.topCandidates.size() == 1 &&
            r.topCandidates[0] == "top", "candidates kept from auto");
  ctx.check(r.nodes.size() == 3, "mid_a subtree 3 nodes");
  ctx.check(hvtest::hasNode(r, "mid_a"), "mid_a root path");
  ctx.check(hvtest::hasNode(r, "mid_a.u_leaf0"), "mid_a leaf0");
  ctx.check(hvtest::hasNode(r, "mid_a.u_leaf1"), "mid_a leaf1");
  const auto* root = hvtest::findNode(r, "mid_a");
  ctx.check(root->depth == 0 && root->parent.empty(), "forced root depth");
}
