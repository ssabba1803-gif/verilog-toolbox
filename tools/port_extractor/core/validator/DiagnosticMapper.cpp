#include "DiagnosticMapper.h"
#include <cctype>
#include "DiagnosticTable.h"

namespace vpe {
namespace {
std::string lowerText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool has(const std::string& hay, const char* w) {
  return hay.find(w) != std::string::npos;
}

std::string detailedHint(const RawDiagnostic& raw,
                         const std::string& fallback) {
  const std::string hay = lowerText(raw.code + " " + raw.message);
  if (has(hay, "couldnotopeninclude") || has(hay, "include file")) {
    return "누락된 헤더가 있으면 입력 파일과 같은 폴더(또는 inc/, include/)에 "
           "두세요";
  }
  if (has(hay, "undeclared") || has(hay, "not declared")) {
    return "정의되지 않은 이름입니다. 누락된 `include 헤더의 define이나 "
           "parameter 이름·철자를 확인하세요";
  }
  if (has(hay, "unknown module")) {
    return "정의되지 않은 하위 모듈/IP는 무시하고 최상위 모듈 포트를 계속 "
           "추출합니다";
  }
  if (has(hay, "expected") || has(hay, "unexpected") || has(hay, "syntax") ||
      has(hay, "token")) {
    return "표시된 줄·열의 괄호, 쉼표, 세미콜론과 키워드 순서를 확인하세요";
  }
  if (has(hay, "duplicate") || has(hay, "redefinition")) {
    return "같은 이름의 포트·선언을 하나로 정리하세요";
  }
  if (has(hay, "not found") || has(hay, "cannot find")) {
    return "모듈 이름과 파일 위치를 확인하세요";
  }
  if (has(hay, "recursive")) {
    return "자기 자신을 인스턴스하는 재귀 구조를 제거하세요";
  }
  if (has(hay, "width") || has(hay, "range") || has(hay, "dimension")) {
    return "범위식과 parameter/define 값을 확인하세요";
  }
  return fallback;
}
}  // namespace

Diagnostic mapSlangDiagnostic(const RawDiagnostic& raw) {
  Diagnostic d;
  d.code = raw.code;
  d.stage = "파싱";
  d.file = raw.file;
  d.line = raw.line;
  d.column = raw.column;
  d.message = raw.message;
  const std::string hay = lowerText(raw.code + " " + raw.message);
  for (const DiagnosticRule& rule : diagnosticTable()) {
    if (hay.find(rule.keyword) == std::string::npos) { continue; }
    d.severity = rule.severity;
    d.fixHint = detailedHint(raw, rule.fixHint);
    return d;
  }
  d.severity = raw.isWarning ? Severity::Warning : Severity::Error;
  d.fixHint = detailedHint(raw,
      "해당 줄의 문법과 이름 선언을 확인하세요");
  return d;
}

Diagnostic makeDiag(Severity severity, const std::string& stage,
                    const std::string& file, int line, int column,
                    const std::string& message, const std::string& hint) {
  Diagnostic d;
  d.severity = severity;
  d.stage = stage;
  d.file = file;
  d.line = line;
  d.column = column;
  d.message = message;
  d.fixHint = hint;
  return d;
}
}  // namespace vpe
