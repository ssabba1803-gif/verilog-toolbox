#include "ReportBook.h"
#include "../scan/PathUtil.h"
#include "DiagKorean.h"

namespace hv {
namespace {

int countSeverity(const std::vector<DiagnosticItem>& items,
                  const std::string& sev) {
  int n = 0;
  for (const DiagnosticItem& d : items) {
    if (d.severity == sev) { n++; }
  }
  return n;
}

std::string locText(const DiagnosticItem& d) {
  return d.file + ":" + std::to_string(d.line) + ":" +
         std::to_string(d.column);
}

void addDiagRows(const HierarchyResult& result, SheetModel& sheet) {
  for (const DiagnosticItem& d : result.diagnostics) {
    const QString hint = toolbox::koreanDiagCause(
        QString::fromStdString(d.code), QString::fromStdString(d.message));
    sheet.rows.push_back({"[" + d.severity + "]", locText(d),
        d.code + ": " + d.message + " — 쉬운 설명: " + hint.toStdString()});
  }
}

void addDupRows(const HierarchyResult& result, SheetModel& sheet) {
  for (const ModuleDef& def : result.moduleDefs) {
    if (!def.duplicate) { continue; }
    sheet.rows.push_back({"중복 정의", def.name,
                          def.file + ":" + std::to_string(def.line)});
  }
}

}  // namespace

SheetModel buildSummarySheet(const HierarchyResult& result) {
  SheetModel sheet;
  sheet.name = "요약·점검";
  sheet.headers = {"항목", "값", "상세"};
  const int errors = countSeverity(result.diagnostics, "ERROR");
  const int warns = countSeverity(result.diagnostics, "WARN");
  int blackboxCount = 0;
  for (const HierarchyNode& n : result.nodes) {
    if (n.blackbox) { blackboxCount++; }
  }
  sheet.rows.push_back({"선택 Top", result.selectedTop,
                        "후보 " +
                        std::to_string(result.topCandidates.size()) + "개"});
  sheet.rows.push_back({"Top 후보", numText(static_cast<int>(
      result.topCandidates.size())), joinCsv(result.topCandidates)});
  sheet.rows.push_back({"총 인스턴스 수", numText(static_cast<int>(
      result.nodes.size())), "블랙박스 " + std::to_string(blackboxCount)});
  sheet.rows.push_back({"최대 깊이", numText(result.maxDepth), ""});
  sheet.rows.push_back({"정의 모듈 수", numText(static_cast<int>(
      result.moduleDefs.size())), ""});
  sheet.rows.push_back({"미정의(파일 누락) 모듈",
      numText(static_cast<int>(result.undefinedModules.size())),
      joinCsv(result.undefinedModules)});
  sheet.rows.push_back({"미사용 모듈",
      numText(static_cast<int>(result.unusedModules.size())),
      joinCsv(result.unusedModules)});
  sheet.rows.push_back({"중복 정의 모듈",
      numText(static_cast<int>(result.duplicateModules.size())),
      joinCsv(result.duplicateModules)});
  sheet.rows.push_back({"문법 오류/경고",
      std::to_string(errors) + " / " + std::to_string(warns), ""});
  for (const auto& kv : result.moduleInstanceCounts) {
    sheet.rows.push_back({"인스턴스 횟수", kv.first,
                          std::to_string(kv.second)});
  }
  addDupRows(result, sheet);
  addDiagRows(result, sheet);
  return sheet;
}

}  // namespace hv
