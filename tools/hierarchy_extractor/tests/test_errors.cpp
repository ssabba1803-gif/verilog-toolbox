#include "TestHarness.h"

HV_TEST(BlackboxMissing) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("blackbox_missing"));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  ctx.check(r.nodes.size() == 4, "4 nodes incl blackbox");
  ctx.check(hvtest::hasNode(r, "top.u_known"), "known_a instance");
  const auto* bb1 = hvtest::findNode(r, "top.u_known.u_ml");
  const auto* bb2 = hvtest::findNode(r, "top.u_missing");
  ctx.check(bb1 != nullptr && bb1->blackbox, "nested blackbox");
  ctx.check(bb2 != nullptr && bb2->blackbox, "top blackbox");
  ctx.check(bb1->moduleName == "missing_leaf", "bb1 module");
  ctx.check(bb2->moduleName == "missing_sub", "bb2 module");
  ctx.check(bb1->parent == "top.u_known" && bb1->depth == 2,
            "bb1 parent depth");
  ctx.check(bb2->parent == "top" && bb2->depth == 1, "bb2 parent depth");
  ctx.check(bb1->portCount == 3 && bb2->portCount == 3, "bb ports");
  ctx.check(hvtest::hasItem(r.undefinedModules, "missing_leaf"),
            "undefined leaf");
  ctx.check(hvtest::hasItem(r.undefinedModules, "missing_sub"),
            "undefined sub");
  ctx.check(hvtest::countSeverity(r.diagnostics, "ERROR") == 2,
            "2 unknown module errors");
  ctx.check(hvtest::hasDiag(r, "known_a.sv", 6), "diag known_a line 6");
  ctx.check(hvtest::hasDiag(r, "top.sv", 7), "diag top line 7");
  ctx.check(r.usedFiles.size() == 2, "2 used files");
}

HV_TEST(DuplicateModule) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("dup_module"));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  ctx.check(r.nodes.size() == 2, "2 nodes");
  const auto* dup = hvtest::findNode(r, "top.u_dup");
  ctx.check(dup != nullptr && dup->moduleName == "dup_mod", "dup inst");
  ctx.check(r.duplicateModules.size() == 1 &&
            r.duplicateModules[0] == "dup_mod", "dup module listed");
  int dupDefs = 0;
  for (const auto& d : r.moduleDefs) {
    if (d.name == "dup_mod" && d.duplicate) { dupDefs++; }
  }
  ctx.check(dupDefs == 2, "both dup definitions marked");
  const std::string usedDup = dup->sourceFile;
  const std::string other =
      usedDup == "dup_a.sv" ? "dup_b.sv" : "dup_a.sv";
  ctx.check(usedDup == "dup_a.sv" || usedDup == "dup_b.sv",
            "used dup file");
  ctx.check(hvtest::hasUnconnected(r, other, "중복"),
            "other dup file marked 중복");
  ctx.check(hvtest::countSeverity(r.diagnostics, "WARN") >= 1,
            "duplicate warning present");
  ctx.check(hvtest::hasDiag(r, "dup_b.sv", 1), "dup diag line");
}

HV_TEST(SyntaxErrorContinue) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("syntax_err"));
  ctx.check(r.ok && r.selectedTop == "top", "ok despite syntax error");
  ctx.check(r.nodes.size() == 3, "3 nodes extracted");
  ctx.check(hvtest::hasNode(r, "top.u_good"), "good instance");
  ctx.check(hvtest::hasNode(r, "top.u_broken"), "broken instance");
  ctx.check(hvtest::countSeverity(r.diagnostics, "ERROR") >= 1,
            "error present");
  ctx.check(hvtest::hasDiag(r, "broken.sv", 6), "broken.sv line 6");
  for (const auto& d : r.diagnostics) {
    if (d.file == "broken.sv") {
      ctx.check(d.severity == "ERROR", "broken diagnostic error");
      ctx.check(d.message.find("';'") != std::string::npos,
                "message mentions semicolon");
    }
  }
  ctx.check(hvtest::hasNode(r, "top"), "top still there");
}
