#include "PortDiagPolicy.h"
#include <cctype>
#include <cstddef>
#include <string>

namespace vpe {
namespace {
std::string lowerDiagText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool hasSlangPrefix(const std::string& code) {
  return code.rfind("slang:", 0) == 0;
}

std::string slangName(const std::string& code) {
  return hasSlangPrefix(code) ? code.substr(6) : code;
}

bool inSet(const std::string& name, const char* const* names, size_t n) {
  for (size_t i = 0; i < n; ++i) {
    if (name == names[i]) { return true; }
  }
  return false;
}

// 정의되지 않은 하위 모듈·프리미티브 인스턴스(무시 대상).
const char* const kMissingChild[] = {"UnknownModule"};
// 포트 선언·연결에 직접 관한 경고만 남긴다.
const char* const kPortWarnings[] = {
    "InputPortCoercion", "OutputPortCoercion",
    "PortWidthExpand", "PortWidthTruncate", "NoTopModules"};
constexpr size_t kMissingChildCount =
    sizeof(kMissingChild) / sizeof(kMissingChild[0]);
constexpr size_t kPortWarningCount =
    sizeof(kPortWarnings) / sizeof(kPortWarnings[0]);
}  // namespace

// 남길 진단과 버릴 진단을 판정한다.
// 1) UnknownModule(정의되지 않은 하위 모듈 인스턴스)은 항상 버린다.
// 2) 구문 오류·include·포트/파라미터 오류 등 실제 오류는 그대로 둔다.
// 3) slang 경고는 포트와 직접 관련된 것(방향 강제, 포트 연결 폭, Top 부재)
//    외에는 본문 내부 분석·린트 경고로 보고 버린다(case, 폭 변환, unused,
//    latch, undriven, 인스턴스 연결 등).
bool isPortIrrelevantSlangDiag(const RawDiagnostic& raw) {
  const std::string name = slangName(raw.code);
  if (inSet(name, kMissingChild, kMissingChildCount)) { return true; }
  if (!hasSlangPrefix(raw.code)) {
    const std::string hay = lowerDiagText(raw.message);
    return hay.find("unknown module") != std::string::npos;
  }
  if (!raw.isWarning) { return false; }
  return !inSet(name, kPortWarnings, kPortWarningCount);
}
}  // namespace vpe
