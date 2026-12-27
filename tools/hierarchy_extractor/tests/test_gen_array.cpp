#include "TestHarness.h"

HV_TEST(GenParam) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("gen_param"));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  ctx.check(r.nodes.size() == 11, "11 nodes");
  ctx.check(hvtest::hasNode(r, "top.u_mid_n2"), "mid n2");
  ctx.check(hvtest::hasNode(r, "top.u_mid_n2.gen_if.u_if_leaf"),
            "gen_if leaf n2");
  ctx.check(hvtest::hasNode(r, "top.u_mid_n2.gen_loop[0].u_l"),
            "gen_loop 0 n2");
  ctx.check(hvtest::hasNode(r, "top.u_mid_n2.gen_loop[1].u_l"),
            "gen_loop 1 n2");
  ctx.check(hvtest::hasNode(r, "top.u_mid_n3.gen_loop[2].u_l"),
            "gen_loop 2 n3");
  ctx.check(!hvtest::hasNode(r, "top.u_mid_n2.gen_loop[2].u_l"),
            "n2 has only 2 iterations");
  ctx.check(hvtest::hasNode(r, "top.u_leaf16"), "leaf16");
  const auto* gl = hvtest::findNode(r, "top.u_mid_n3.gen_loop[2].u_l");
  ctx.check(gl->depth == 2 && gl->parent == "top.u_mid_n3",
            "gen leaf depth parent");
  ctx.check(gl->moduleName == "leaf" && gl->instanceName == "u_l",
            "gen leaf names");
  const auto* mid3 = hvtest::findNode(r, "top.u_mid_n3");
  ctx.check(mid3->childCount == 4, "mid n3 4 children");
  ctx.check(mid3->portCount == 3, "mid n3 ports");
  const auto* mid2 = hvtest::findNode(r, "top.u_mid_n2");
  ctx.check(mid2->childCount == 3, "mid n2 3 children");
  const auto& c = r.moduleInstanceCounts;
  auto countOf = [&c](const std::string& k) {
    auto it = c.find(k);
    return it == c.end() ? 0 : it->second;
  };
  ctx.check(countOf("leaf") == 8, "8 leaf instances");
  ctx.check(countOf("mid") == 2, "2 mid instances");
  ctx.check(countOf("top") == 1, "1 top instance");
  ctx.check(r.maxDepth == 2, "max depth 2");
  ctx.check(r.diagnostics.empty(), "no diagnostics");
}
