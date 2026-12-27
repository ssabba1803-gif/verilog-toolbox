#include "TestHarness.h"

HV_TEST(NestedVh) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("nested_vh"));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  ctx.check(r.nodes.size() == 3, "3 nodes");
  ctx.check(hvtest::hasNode(r, "top"), "top");
  ctx.check(hvtest::hasNode(r, "top.u_sub"), "u_sub");
  ctx.check(hvtest::hasNode(r, "top.u_sub.u_deep"), "u_deep");
  ctx.check(r.diagnostics.empty(), "no include diagnostics");
  ctx.check(r.includeDirs.size() == 3, "3 auto incdirs");
  ctx.check(hvtest::hasItem(r.includeDirs, "rtl/inc"), "incdir rtl/inc");
  ctx.check(hvtest::hasItem(r.includeDirs, "rtl/sub/inc"),
            "incdir rtl/sub/inc");
  ctx.check(hvtest::hasItem(r.includeDirs, "rtl/sub/deep/hdr"),
            "incdir deeper hdr");
  ctx.check(r.usedHeaders.size() == 3, "3 used headers");
  ctx.check(hvtest::hasItem(r.usedHeaders, "rtl/inc/top_defs.vh"),
            "top header used");
  ctx.check(hvtest::hasItem(r.usedHeaders, "rtl/sub/inc/sub_defs.vh"),
            "sub header used");
  ctx.check(hvtest::hasItem(r.usedHeaders,
                            "rtl/sub/deep/hdr/deep_defs.svh"),
            "deep header used");
  ctx.check(r.unconnected.empty(), "no unconnected");
  ctx.check(r.usedFiles.size() == 3, "3 used sources");
}

HV_TEST(IfdefMacro) {
  const hv::ScanConfig cfgNoTop =
      hvtest::folderConfig("ifdef_macro");
  const hv::HierarchyResult amb = hv::extractHierarchy(cfgNoTop);
  ctx.check(amb.ok && amb.selectedTop.empty(), "ambiguous top");
  ctx.check(amb.topCandidates.size() == 2, "2 candidates");
  ctx.check(hvtest::hasItem(amb.topCandidates, "top"), "top candidate");
  ctx.check(hvtest::hasItem(amb.topCandidates, "mem_fpga"),
            "unused branch candidate");
  ctx.check(amb.nodes.empty(), "no nodes while ambiguous");

  const hv::HierarchyResult sim =
      hv::extractHierarchy(hvtest::folderConfig("ifdef_macro", "top"));
  ctx.check(sim.ok && sim.selectedTop == "top", "sim top ok");
  ctx.check(sim.nodes.size() == 2, "sim 2 nodes");
  const auto* m0 = hvtest::findNode(sim, "top.u_mem");
  ctx.check(m0 != nullptr && m0->moduleName == "mem_sim",
            "sim branch mem_sim");
  ctx.check(hvtest::hasUnconnected(sim, "mem_fpga.sv", "미사용"),
            "mem_fpga unconnected");
  ctx.check(hvtest::hasItem(sim.unusedModules, "mem_fpga"),
            "mem_fpga unused module");

  hv::ScanConfig cfg = hvtest::folderConfig("ifdef_macro", "top");
  cfg.defines["FPGA_MEM"] = "";
  const hv::HierarchyResult fpga = hv::extractHierarchy(cfg);
  ctx.check(fpga.ok && fpga.nodes.size() == 2, "fpga 2 nodes");
  const auto* m1 = hvtest::findNode(fpga, "top.u_mem");
  ctx.check(m1 != nullptr && m1->moduleName == "mem_fpga",
            "fpga branch mem_fpga");
  ctx.check(hvtest::hasUnconnected(fpga, "mem_sim.sv", "미사용"),
            "mem_sim unconnected");
  ctx.check(fpga.diagnostics.empty(), "no diagnostics");
}
