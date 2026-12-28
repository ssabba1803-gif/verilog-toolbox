#include "FolderBatchInternal.h"
#include "PipelineInternal.h"

namespace vpe {
namespace batch {
namespace {
bool copyError(const Diagnostic& d, BatchItemResult& item) {
  item.errorCount += 1;
  if (!item.error.empty()) { return false; }
  item.error = d.message;
  item.hint = d.fixHint;
  item.line = d.line;
  item.column = d.column;
  item.code = d.code;
  item.snippet = d.snippet;
  item.kind = "code";
  return true;
}
}  // namespace

void describeError(const ExtractResult& res, BatchItemResult& item) {
  for (const Diagnostic& d : res.diagnostics) {
    if (d.severity != Severity::Error) { continue; }
    copyError(d, item);
  }
  if (!item.error.empty()) { return; }
  item.error = "원인을 알 수 없는 분석 오류입니다.";
  item.hint = "파일 문법과 최상위 모듈을 확인하세요.";
  item.kind = "code";
  item.errorCount = 1;
}

void describeWarnings(const ExtractResult& res, BatchItemResult& item) {
  for (const Diagnostic& d : res.diagnostics) {
    if (d.severity != Severity::Warning) { continue; }
    item.warningCount += 1;
    if (!item.warning.empty()) { continue; }
    item.warning = d.message;
    item.warningLine = d.line;
    item.warningCode = d.code;
    item.warningSnippet = d.snippet;
    item.warningHint = d.fixHint;
  }
}
}  // namespace batch
}  // namespace vpe
