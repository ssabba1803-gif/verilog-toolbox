#include <cctype>
#include <string>
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
namespace {
std::string lowerSoftenText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool isSoftError(const Diagnostic& d) {
  const std::string hay = lowerSoftenText(d.code + " " + d.message);
  static const char* words[] = {
      "undeclared", "not declared", "unknown identifier",
      "couldnotopeninclude", "include file", "unknown module",
      "not defined", "width", "range", "dimension", "parameter",
      "implicit", "could not resolve", "cannot resolve",
      "failed to resolve"};
  for (const char* w : words) {
    if (hay.find(w) != std::string::npos) { return true; }
  }
  return false;
}

bool hasUsableModule(const FrontendResult& fr) {
  for (const RawModule& m : fr.modules) {
    if (!m.ports.empty()) { return true; }
  }
  return false;
}
}  // namespace

// 표는 살릴 수 있는 상태(모듈·포트가 만들어짐)면 macro·include·폭 미확정
// 오류는 경고로 낮춰 최대한 포트를 추출한다. 구문 오류 등은 그대로 막는다.
void softenParseErrors(const PreparedInputs& prep, const FrontendResult& fr,
                       ExtractResult& res) {
  (void)prep;
  if (!hasUsableModule(fr)) { return; }
  for (Diagnostic& d : res.diagnostics) {
    if (d.severity != Severity::Error || d.stage != "파싱") { continue; }
    if (!isSoftError(d)) { continue; }
    d.severity = Severity::Warning;
    d.fixHint += " (경고로 처리하고 포트 추출을 계속했습니다)";
  }
}
}  // namespace pipeline
}  // namespace vpe
