#include <QTemporaryDir>
#include "TestHarness.h"
#include "progress_util.h"

// 탑 후보는 하위(서브트리) 인스턴스 수 내림차순 → 이름 오름차순으로 정렬된다.
HV_TEST(TopCandidatesSortedWithCounts) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString dir = tmp.path();
  pgutil::writeFile(dir + "/leaf.sv",
      "module leaf(input wire a, output wire b);\n"
      "  assign b = ~a;\nendmodule\n");
  pgutil::writeFile(dir + "/alpha.sv",
      "module alpha(input wire a, output wire b);\n"
      "  leaf u_l0(.a(a), .b(b));\n  leaf u_l1(.a(a), .b());\nendmodule\n");
  pgutil::writeFile(dir + "/zeta.sv",
      "module zeta(input wire a, output wire b);\n"
      "  leaf u_l0(.a(a), .b(b));\n  leaf u_l1(.a(a), .b());\nendmodule\n");
  pgutil::writeFile(dir + "/tb_foo.sv",
      "module tb_foo;\n  wire a; wire b;\n  leaf u_dut(.a(a), .b(b));\n"
      "endmodule\n");
  pgutil::writeFile(dir + "/solo.sv",
      "module solo(input wire a, output wire b);\n"
      "  assign b = a;\nendmodule\n");
  hv::ScanConfig cfg;
  cfg.inputs = {dir.toStdString()};
  const hv::HierarchyResult r = hv::extractHierarchy(cfg);
  ctx.check(r.ok, "ok");
  ctx.check(r.selectedTop.empty(), "ambiguous stays unselected");
  ctx.check(r.topCandidates.size() == 4, "4 candidates");
  ctx.check(r.topCandidateInstances.size() == 4, "counts parallel");
  const char* want[4] = {"alpha", "zeta", "tb_foo", "solo"};
  const int wantN[4] = {2, 2, 1, 0};
  for (int i = 0; i < 4 && i < (int)r.topCandidates.size(); ++i) {
    ctx.check(r.topCandidates[i] == want[i], "order " + std::to_string(i));
    ctx.check(i < (int)r.topCandidateInstances.size() &&
              r.topCandidateInstances[i] == wantN[i],
              "count " + std::to_string(i));
  }
  // 탑을 명시하면 정렬과 무관하게 그 탑만 펼친다.
  hv::ScanConfig forced = cfg;
  forced.topModule = "zeta";
  const hv::HierarchyResult fr = hv::extractHierarchy(forced);
  ctx.check(fr.ok && fr.selectedTop == "zeta", "forced top kept");
  ctx.check(fr.nodes.size() == 3, "forced subtree 3 nodes");
}
