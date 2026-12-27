#include "TestHarness.h"
#include "report/DepthFilter.h"
#include "report/ReportBook.h"
#include "report/TreeText.h"

HV_TEST(DepthFilteredExport) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("basic_hier"));
  ctx.check(r.nodes.size() == 9 && r.maxDepth == 2, "full 9 nodes depth 2");
  ctx.check(hv::countWithinDepth(r, 1) == 4, "depth<=1 = 4 nodes");
  ctx.check(hv::nodesWithinDepth(r, 1).size() == 4, "filtered vector 4");
  ctx.check(hv::nodesWithinDepth(r, -1).size() == 9, "all with -1");
  const std::string tree = hv::buildTreeText(r, 1);
  ctx.check(tree.rfind("# 표시 깊이 ≤ 1", 0) == 0, "tree header depth");
  ctx.check(tree.find("u_leaf0") == std::string::npos, "leaf hidden");
  ctx.check(tree.find("u_a0 (mid_a)") != std::string::npos,
            "depth1 shown");
  ctx.check(hv::buildTreeText(r).find("#") == std::string::npos,
            "full tree no header");
  const hv::ReportBook book = hv::buildReportBook(r, 1);
  ctx.check(book.sheets.size() == 4, "4 sheets");
  ctx.check(book.sheets[0].name == "전체 계층 표 (깊이 ≤ 1)",
            "sheet0 name suffix");
  ctx.check(book.sheets[0].rows.size() == 4 &&
                book.sheets[0].headers.size() == 8,
            "hier sheet 4 rows 8 cols");
  ctx.check(book.sheets[1].name == "트리 보기 (깊이 ≤ 1)",
            "sheet1 name suffix");
  ctx.check(book.sheets[1].rows.size() == 4, "tree sheet 4 rows");
  ctx.check(book.sheets[2].name == "요약·점검", "summary keeps full name");
  ctx.check(book.sheets[2].rows[0][0] == "표시 깊이", "summary depth note");
  ctx.check(book.sheets[2].rows[0][1].find("≤ 1") != std::string::npos,
            "summary note text");
  ctx.check(book.sheets[3].name == "미연결 파일", "unconnected keeps name");
  const hv::ReportBook full = hv::buildReportBook(r, -1);
  ctx.check(full.sheets[0].name == "전체 계층 표" &&
                full.sheets[0].rows.size() == 9,
            "full book unchanged");
}
