#include "OutputPrint.h"
#include <QString>
#include <cstdio>
#include "DiagKorean.h"

namespace vpecli {
void printDiagnostics(const vpe::ExtractResult& res) {
  for (const vpe::Diagnostic& d : res.diagnostics) {
    FILE* out = d.severity == vpe::Severity::Error ? stderr : stdout;
    const QString cause = toolbox::koreanDiagCause(
        QString::fromStdString(d.code), QString::fromStdString(d.message));
    std::fprintf(out, "[%s] %s:%d:%d %s", vpe::severityText(d.severity),
                 d.file.c_str(), d.line, d.column,
                 cause.toStdString().c_str());
    if (!d.message.empty() && !cause.contains(
            QString::fromStdString(d.message))) {
      std::fprintf(out, " — %s", d.message.c_str());
    }
    std::fprintf(out, "\n");
    if (!d.snippet.empty()) {
      std::fprintf(out, "    코드: %s\n", d.snippet.c_str());
    }
    if (!d.fixHint.empty()) {
      std::fprintf(out, "    해결: %s\n", d.fixHint.c_str());
    }
  }
}
}  // namespace vpecli
