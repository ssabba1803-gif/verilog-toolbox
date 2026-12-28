#include "TopLinkSlangInternal.h"
#include "TopLinkPrepare.h"

#ifdef VPE_HAS_SLANG
#include <string_view>
#include <slang/diagnostics/DiagnosticEngine.h>
#include <slang/util/Util.h>
#include "../file_guard/PathUtil.h"
#include "../validator/DiagnosticMapper.h"
#include "../validator/PortDiagPolicy.h"

namespace vpe {
namespace topslang {
using namespace slang;

std::string mapFile(const TopSlangRequest& req, const std::string& f) {
  auto it = req.fileToOrig.find(f);
  if (it != req.fileToOrig.end()) { return it->second; }
  const std::string key = pathKey(f);
  for (const auto& kv : req.fileToOrig) {
    if (pathKey(kv.first) == key) { return kv.second; }
  }
  return f;
}

bool isTopOrig(const TopSlangRequest& req, const std::string& orig) {
  const std::string key = pathKey(orig);
  for (const std::string& t : req.topOrigFiles) {
    if (pathKey(t) == key) { return true; }
  }
  return false;
}

namespace {
std::string diagCode(const slang::Diagnostic& d) {
  const std::string_view name = slang::toString(d.code);
  if (!name.empty()) { return "slang:" + std::string(name); }
  return "slang:" + std::to_string(d.code.getCode());
}

void addDiagnostic(const slang::Diagnostic& d, const SourceManager& sm,
                   const TopSlangRequest& req, TopSlangOutcome& out) {
  const std::string orig =
      mapFile(req, std::string(sm.getFileName(d.location)));
  if (orig.empty() || !isTopOrig(req, orig)) { return; }
  RawDiagnostic rd;
  rd.code = diagCode(d);
  rd.isWarning = !d.isError();
  rd.line = static_cast<int>(sm.getLineNumber(d.location));
  rd.column = static_cast<int>(sm.getColumnNumber(d.location));
  rd.file = orig;
  DiagnosticEngine engine(sm);
  rd.message = engine.formatMessage(d);
  if (isPortIrrelevantSlangDiag(rd)) { return; }
  Diagnostic mapped = mapSlangDiagnostic(rd);
  mapped.severity = Severity::Warning;  // 포트 목록은 살리고 경고로만 알림
  mapped.stage = "Top 연동";
  if (!req.topOrigFiles.empty() &&
      pathKey(orig) == pathKey(req.topOrigFiles[0])) {
    fillSnippet(mapped, req.topText);
  }
  out.diagnostics.push_back(mapped);
}
}  // namespace

void addTopDiags(ast::Compilation& comp, const SourceManager& sm,
                 const TopSlangRequest& req, TopSlangOutcome& out) {
  for (const slang::Diagnostic& d : comp.getAllDiagnostics()) {
    addDiagnostic(d, sm, req, out);
  }
}
}  // namespace topslang
}  // namespace vpe
#endif
