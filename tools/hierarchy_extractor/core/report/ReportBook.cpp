#include "ReportBook.h"

namespace hv {

std::string numText(int value) { return std::to_string(value); }

std::string numText(uint64_t value) { return std::to_string(value); }

ReportBook buildReportBook(const HierarchyResult& result) {
  ReportBook book;
  book.sheets.push_back(buildHierarchySheet(result));
  book.sheets.push_back(buildTreeSheet(result));
  book.sheets.push_back(buildSummarySheet(result));
  book.sheets.push_back(buildUnconnectedSheet(result));
  return book;
}

}  // namespace hv
