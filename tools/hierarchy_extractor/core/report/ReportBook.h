#pragma once
#include <string>
#include <vector>
#include "../types/ReportTypes.h"
#include "../types/ResultTypes.h"

namespace hv {

SheetModel buildHierarchySheet(const HierarchyResult& result);
SheetModel buildTreeSheet(const HierarchyResult& result);
SheetModel buildSummarySheet(const HierarchyResult& result);
SheetModel buildUnconnectedSheet(const HierarchyResult& result);
ReportBook buildReportBook(const HierarchyResult& result);

std::string numText(int value);
std::string numText(uint64_t value);

}  // namespace hv
