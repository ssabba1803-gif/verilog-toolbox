#include "TestHarness.h"
#include "report/ReportBook.h"
#include "report/TreeText.h"
#include "scan/FilelistWriter.h"

HV_TEST(ReportBook) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("basic_hier"));
  const hv::ReportBook book = hv::buildReportBook(r);
  ctx.check(book.sheets.size() == 4, "4 sheets");
  const char* names[4] = {"전체 계층 표", "트리 보기", "요약·점검",
                          "미연결 파일"};
  for (int i = 0; i < 4; i++) {
    ctx.check(book.sheets[i].name == names[i],
              std::string("sheet name ") + names[i]);
  }
  const hv::SheetModel& hs = book.sheets[0];
  ctx.check(hs.headers.size() == 8, "8 hierarchy columns");
  ctx.check(hs.rows.size() == 9, "9 hierarchy rows");
  for (const auto& row : hs.rows) {
    if (row[1] == "top.u_a0") {
      ctx.check(row[0] == "1" && row[2] == "mid_a", "row depth module");
      ctx.check(row[3] == "u_a0" && row[4] == "top", "row inst parent");
      ctx.check(row[5] == "mid_a.sv", "row source file");
      ctx.check(row[6] == "4" && row[7] == "2", "row counts");
    }
  }
  const hv::SheetModel& ts = book.sheets[1];
  ctx.check(ts.headers.size() == 1 && ts.rows.size() == 9, "tree sheet");
  ctx.check(ts.rows[0][0] == "top (top)", "tree sheet top");
  const std::string tree = hv::buildTreeText(r);
  ctx.check(tree.find("  u_a0 (mid_a)\n") != std::string::npos,
            "tree text indent");
  ctx.check(tree.find("    u_leaf0 (leaf)") != std::string::npos,
            "tree text level 2");
  const hv::SheetModel& ss = book.sheets[2];
  bool hasTotal = false;
  for (const auto& row : ss.rows) {
    if (row[0] == "총 인스턴스 수") { hasTotal = true; }
  }
  ctx.check(hasTotal, "summary total row");
  const hv::SheetModel& us = book.sheets[3];
  ctx.check(us.headers.size() == 5, "unconnected 5 columns");
  ctx.check(us.rows.empty(), "no unconnected rows");
}

HV_TEST(UnconnectedSheetAndFilelist) {
  const hv::HierarchyResult r = hv::extractHierarchy(
      hvtest::folderConfig("unconnected_files", "top"));
  const hv::ReportBook book = hv::buildReportBook(r);
  const hv::SheetModel& us = book.sheets[3];
  ctx.check(us.rows.size() == 2, "2 unconnected rows");
  for (const auto& row : us.rows) {
    ctx.check(row.size() == 5, "row has 5 columns");
    if (row[0] == "unused_mod.sv") {
      ctx.check(row[1] == "unused_mod" && row[2] == "미사용",
                "unused source row");
    }
  }
  const std::string f = hv::buildUsedFilelist(r);
  ctx.check(f.find("top.sv") != std::string::npos, "f has top");
  ctx.check(f.find("used_a.sv") != std::string::npos, "f has used_a");
  ctx.check(f.find("used_b.sv") != std::string::npos, "f has used_b");
  ctx.check(f.find("unused_mod.sv") == std::string::npos,
            "f excludes unused");
  ctx.check(f.find("+incdir+inc") != std::string::npos, "f has incdir");
}
