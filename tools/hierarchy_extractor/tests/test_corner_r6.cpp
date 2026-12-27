#include <QTemporaryDir>
#include "TestHarness.h"
#include "r6_util.h"

HV_TEST(HierR6CircularInstances) {
  QTemporaryDir tmp;
  ctx.check(r6util::writeFile(tmp.path(), "a.sv",
                              "module a; b u_b(); endmodule\n"), "a");
  ctx.check(r6util::writeFile(tmp.path(), "b.sv",
                              "module b; a u_a(); endmodule\n"), "b");
  const hv::HierarchyResult r =
      hv::extractHierarchy(r6util::dirConfig(tmp.path()));
  ctx.check(!r.ok || !r.diagnostics.empty(),
            "circular instance is flagged");
  ctx.check(r.nodes.size() < 64, "circular expansion is bounded");
}

HV_TEST(HierR6NestedGenerateLoops) {
  QTemporaryDir tmp;
  const std::string leaf =
      "module leaf(input logic a, output logic y);\n"
      "  assign y = a;\nendmodule\n";
  const std::string top =
      "module top;\n"
      "  logic [3:0] a, y;\n"
      "  genvar i, j;\n"
      "  generate\n"
      "    for (i = 0; i < 2; i++) begin : g_i\n"
      "      for (j = 0; j < 3; j++) begin : g_j\n"
      "        leaf u_l (.a(a[i]), .y(y[i]));\n"
      "      end\n"
      "    end\n"
      "  endgenerate\n"
      "endmodule\n";
  ctx.check(r6util::writeFile(tmp.path(), "leaf.sv", leaf), "leaf");
  ctx.check(r6util::writeFile(tmp.path(), "top.sv", top), "top");
  const hv::HierarchyResult r =
      hv::extractHierarchy(r6util::dirConfig(tmp.path()));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  ctx.check(r.nodes.size() == 7, "top + 6 leaves");
  ctx.check(hvtest::hasNode(r, "top.g_i[1].g_j[2].u_l"),
            "nested loop leaf path");
  const auto* n = hvtest::findNode(r, "top.g_i[0].g_j[1].u_l");
  ctx.check(n != nullptr && n->parent == "top" && n->depth == 1,
            "nested leaf parent is top");
  const auto* t = hvtest::findNode(r, "top");
  ctx.check(t != nullptr && t->childCount == 6, "top childCount 6");
  ctx.check(r.maxDepth == 1, "maxDepth 1");
}

HV_TEST(HierR6EscapedIdentifier) {
  QTemporaryDir tmp;
  const std::string leaf =
      "module leaf(input logic a, output logic y);\n"
      "  assign y = a;\nendmodule\n";
  const std::string top =
      "module top(input logic a, output logic y);\n"
      "  wire \\sig[0] ;\n"
      "  assign \\sig[0] = a;\n"
      "  leaf \\u_leaf[0] (.a(\\sig[0] ), .y(y));\n"
      "endmodule\n";
  ctx.check(r6util::writeFile(tmp.path(), "leaf.sv", leaf), "leaf");
  ctx.check(r6util::writeFile(tmp.path(), "top.sv", top), "top");
  const hv::HierarchyResult r =
      hv::extractHierarchy(r6util::dirConfig(tmp.path(), "top"));
  ctx.check(r.ok && r.selectedTop == "top", "ok escaped top");
  ctx.check(r.nodes.size() == 2, "top + escaped leaf");
  bool found = false;
  for (const auto& n : r.nodes) {
    if (n.moduleName == "leaf") { found = true; }
  }
  ctx.check(found, "escaped leaf node present");
}
