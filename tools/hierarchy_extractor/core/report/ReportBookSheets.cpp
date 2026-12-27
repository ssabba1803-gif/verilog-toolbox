#include "ReportBook.h"
#include "TreeText.h"

namespace hv {

SheetModel buildHierarchySheet(const HierarchyResult& result) {
  SheetModel sheet;
  sheet.name = "전체 계층 표";
  sheet.headers = {"Depth", "Full Hierarchy Path", "Module Name",
                   "Instance Name", "Parent", "Source File",
                   "포트 수", "하위 수"};
  for (const HierarchyNode& n : result.nodes) {
    std::string mod = n.moduleName;
    if (n.blackbox) { mod += " (미정의/블랙박스)"; }
    sheet.rows.push_back({
        numText(n.depth), n.fullPath, mod, n.instanceName, n.parent,
        n.sourceFile, numText(n.portCount), numText(n.childCount)});
  }
  return sheet;
}

SheetModel buildTreeSheet(const HierarchyResult& result) {
  SheetModel sheet;
  sheet.name = "트리 보기";
  sheet.headers = {"Tree"};
  for (const HierarchyNode& n : result.nodes) {
    sheet.rows.push_back({treeLine(n)});
  }
  return sheet;
}

SheetModel buildUnconnectedSheet(const HierarchyResult& result) {
  SheetModel sheet;
  sheet.name = "미연결 파일";
  sheet.headers = {"파일 경로", "포함 모듈명", "추정 사유", "크기",
                   "수정 시각"};
  for (const UnconnectedFile& f : result.unconnected) {
    sheet.rows.push_back({f.path, f.modules, f.reason,
                          numText(f.sizeBytes), f.mtime});
  }
  return sheet;
}

}  // namespace hv
