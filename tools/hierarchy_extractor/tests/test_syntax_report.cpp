#include "TestHarness.h"
#include "report/ReportBook.h"

HV_TEST(FolderSyntaxReport) {
  const hv::SyntaxReport good =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("basic_hier"));
  ctx.check(good.ok && good.filesChecked == 4, "basic 4 files");
  ctx.check(good.errorCount == 0 && good.warningCount == 0, "basic clean");
  ctx.check(good.cleanFiles.size() == 4, "basic 4 clean files");
  ctx.check(good.text.find("(없음)") != std::string::npos, "txt none");

  const hv::SyntaxReport bad =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("syntax_err"));
  ctx.check(bad.ok && bad.filesChecked == 3, "syntax_err 3 files");
  ctx.check(bad.errorCount >= 1, "syntax_err error count");
  ctx.check(bad.cleanFiles.size() == 2, "syntax_err 2 clean files");
  ctx.check(hvtest::hasItem(bad.cleanFiles, "top.sv"), "top clean");
  ctx.check(hvtest::hasItem(bad.cleanFiles, "good_a.sv"), "good_a clean");
  ctx.check(bad.text.find("[ERROR]") != std::string::npos, "txt ERROR");
  ctx.check(bad.text.find("broken.sv:6") != std::string::npos,
            "txt broken line");
  ctx.check(bad.text.find("3단 오류 배지") != std::string::npos,
            "txt badge guide");
}

HV_TEST(FolderSyntaxBlackbox) {
  const hv::SyntaxReport rep =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("blackbox_missing"));
  ctx.check(rep.ok && rep.filesChecked == 2, "2 files checked");
  ctx.check(rep.errorCount == 2, "2 errors");
  ctx.check(rep.cleanFiles.empty(), "no clean files");
  ctx.check(hvtest::hasItem(rep.undefinedModules, "missing_leaf"),
            "undefined leaf in syntax report");
  ctx.check(hvtest::hasItem(rep.undefinedModules, "missing_sub"),
            "undefined sub in syntax report");
  ctx.check(rep.text.find("미정의/블랙박스") != std::string::npos,
            "txt blackbox section");
}

HV_TEST(BlackboxSheetMarker) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("blackbox_missing"));
  const hv::ReportBook book = hv::buildReportBook(r);
  bool marker = false;
  for (const auto& row : book.sheets[0].rows) {
    if (row[1] == "top.u_missing") {
      marker = row[2].find("미정의/블랙박스") != std::string::npos;
    }
  }
  ctx.check(marker, "blackbox marker in sheet");
}

HV_TEST(FolderSyntaxIncludesUnconnected) {
  const hv::SyntaxReport rep =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("unconnected_files"));
  ctx.check(rep.ok && rep.filesChecked == 4, "all 4 .sv checked");
  ctx.check(rep.cleanFiles.size() == 4, "4 clean incl unused_mod");
  ctx.check(hvtest::hasItem(rep.checkedFiles, "unused_mod.sv"),
            "unconnected file checked");
  ctx.check(hvtest::hasItem(rep.checkedFiles, "top.sv"), "top checked");
}
