#include "SyntaxReport.h"
#include <iomanip>
#include <sstream>
#include "DiagKorean.h"

namespace hv {
namespace {

std::string diagLine(const DiagnosticItem& d) {
  std::ostringstream os;
  os << "[" << d.severity << "] " << d.file << ":" << d.line << ":"
     << d.column << " (" << d.code << ")";
  return os.str();
}

}  // namespace

std::string buildSyntaxReportText(const SyntaxReport& report) {
  std::ostringstream os;
  os << "============================================================\n";
  os << " Verilog 폴더 전체 문법 검사 리포트 (slang v9.0)\n";
  os << "============================================================\n";
  os << " 검사 파일 수 : " << report.filesChecked << "\n";
  os << " 에러 건수    : " << report.errorCount << "\n";
  os << " 경고 건수    : " << report.warningCount << "\n";
  os << " 소요 시간    : " << std::fixed << std::setprecision(3)
     << report.elapsedMs << " ms\n";
  os << " 대상 폴더    : " << report.rootDir << "\n";
  if (!report.fatalError.empty()) {
    os << " 실행 오류    : " << report.fatalError << "\n";
  }
  os << "\n[오류·경고 상세]\n";
  if (report.diagnostics.empty()) { os << "  (없음)\n"; }
  for (const DiagnosticItem& d : report.diagnostics) {
    os << diagLine(d) << "\n";
    os << "  원인: " << d.message << "\n";
    os << "  쉬운 설명: " << toolbox::koreanDiagCause(
              QString::fromStdString(d.code),
              QString::fromStdString(d.message)).toStdString() << "\n";
    os << "  해결: 해당 파일·줄을 확인해 수정하세요.\n";
  }
  os << "\n[정상(이슈 0건) 파일]\n";
  if (report.cleanFiles.empty()) { os << "  (없음)\n"; }
  for (const std::string& f : report.cleanFiles) { os << "  - " << f << "\n"; }
  os << "\n[미정의/블랙박스 참고]\n";
  if (report.undefinedModules.empty()) { os << "  (없음)\n"; }
  for (const std::string& m : report.undefinedModules) {
    os << "  - " << m << " (파일 없음: 블랙박스로 계속 진행)\n";
  }
  os << "\n[3단 오류 배지 안내]\n";
  os << "  [Verilog 코드 수정] 파일 경로 -> 줄·열 -> 원인·해결 순서로\n";
  os << "  확인하세요. 오류가 있어도 나머지 파일 검사와 계층 추출은\n";
  os << "  계속 진행됩니다.\n";
  return os.str();
}

}  // namespace hv
