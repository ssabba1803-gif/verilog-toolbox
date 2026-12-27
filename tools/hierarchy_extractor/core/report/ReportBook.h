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
// maxDepth >= 0: 계층 표·트리 시트만 해당 깊이까지 자르고 시트 이름에
// "(깊이 ≤ N)"을 붙인다. 요약·점검·미연결 파일 시트는 항상 전체 기준.
ReportBook buildReportBook(const HierarchyResult& result, int maxDepth);

std::string numText(int value);
std::string numText(uint64_t value);

}  // namespace hv
