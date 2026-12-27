#include "ReportBook.h"
#include <cstdlib>
#include "DepthFilter.h"
#include "TreeText.h"

namespace hv {
namespace {

SheetModel filteredHierarchySheet(const SheetModel& full, int maxDepth) {
  SheetModel out;
  out.name = full.name;
  out.headers = full.headers;
  for (const auto& row : full.rows) {
    if (row.empty()) { continue; }
    if (std::atoi(row[0].c_str()) <= maxDepth) { out.rows.push_back(row); }
  }
  return out;
}

SheetModel filteredTreeSheet(const HierarchyResult& result, int maxDepth,
                             const std::string& suffix) {
  const std::vector<HierarchyNode> nodes =
      nodesWithinDepth(result, maxDepth);
  SheetModel ts;
  ts.name = "트리 보기" + suffix;
  ts.headers = {"Tree"};
  for (const HierarchyNode& n : nodes) { ts.rows.push_back({treeLine(n)}); }
  return ts;
}

}  // namespace

ReportBook buildReportBook(const HierarchyResult& result, int maxDepth) {
  if (maxDepth < 0) { return buildReportBook(result); }
  const std::string suffix = " (깊이 ≤ " + std::to_string(maxDepth) + ")";
  const int shown = countWithinDepth(result, maxDepth);
  ReportBook book;
  SheetModel hs = filteredHierarchySheet(buildHierarchySheet(result),
                                         maxDepth);
  hs.name += suffix;
  book.sheets.push_back(hs);
  book.sheets.push_back(filteredTreeSheet(result, maxDepth, suffix));
  SheetModel ss = buildSummarySheet(result);
  const std::string note = "≤ " + std::to_string(maxDepth) + " (표시 " +
      std::to_string(shown) + " / 전체 " +
      std::to_string(result.nodes.size()) + " 노드)";
  ss.rows.insert(ss.rows.begin(), {"표시 깊이", note, ""});
  book.sheets.push_back(ss);
  book.sheets.push_back(buildUnconnectedSheet(result));
  return book;
}

}  // namespace hv
