#include "DiagConvert.h"
#include "../scan/PathUtil.h"
#include <algorithm>
#include <set>
#ifdef HIER_HAS_SLANG
#include <slang/text/SourceManager.h>
#include <slang/diagnostics/DiagnosticEngine.h>
#include <slang/diagnostics/Diagnostics.h>

namespace hv {
namespace {

std::string diagKey(const DiagnosticItem& d) {
  return d.severity + "|" + d.code + "|" + d.file + "|" +
         std::to_string(d.line) + ":" + std::to_string(d.column) + "|" +
         d.message;
}

bool diagLess(const DiagnosticItem& a, const DiagnosticItem& b) {
  if (a.file != b.file) { return a.file < b.file; }
  if (a.line != b.line) { return a.line < b.line; }
  if (a.column != b.column) { return a.column < b.column; }
  if (a.severity != b.severity) { return a.severity < b.severity; }
  return a.code < b.code;
}

}  // namespace

void convertDiagnostics(slang::ast::Compilation& comp,
                        const slang::SourceManager& sm,
                        const std::string& rootDir,
                        std::vector<DiagnosticItem>& out) {
  slang::DiagnosticEngine engine(sm);
  std::set<std::string> seen;
  for (const slang::Diagnostic& d : comp.getAllDiagnostics()) {
    DiagnosticItem item;
    item.severity = d.isError() ? "ERROR" : "WARN";
    item.code = std::string(slang::toString(d.code));
    if (item.code.empty()) {
      item.code = "slang:" + std::to_string(d.code.getCode());
    }
    const std::string rawFile(sm.getFileName(d.location));
    item.file = rawFile.empty() ? "" : makeRelative(rawFile, rootDir);
    item.line = static_cast<int>(sm.getLineNumber(d.location));
    item.column = static_cast<int>(sm.getColumnNumber(d.location));
    item.message = engine.formatMessage(d);
    if (seen.insert(diagKey(item)).second) { out.push_back(item); }
  }
  std::sort(out.begin(), out.end(), diagLess);
}

}  // namespace hv
#endif
