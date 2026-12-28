#include "TopLinkSlangInternal.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/ast/types/Type.h>
#include "TopLinkConcat.h"
#include "../validator/DiagnosticMapper.h"

namespace vpe {
namespace topslang {
using namespace slang;
using namespace slang::ast;
namespace {

int portWidthOf(const InstanceSymbol& inst, const std::string& name) {
  for (const Symbol* ps : inst.body.getPortList()) {
    if (ps->kind != SymbolKind::Port) { continue; }
    const PortSymbol& p = ps->as<PortSymbol>();
    if (std::string(p.name) != name) { continue; }
    return static_cast<int>(p.getType().getBitWidth());
  }
  return 0;
}

void addConcatWarning(const TopSlangRequest& req, int line,
                      const topconcat::Issue& issue, TopSlangOutcome& out) {
  const std::string topFile = req.topOrigFiles.empty()
      ? std::string() : req.topOrigFiles[0];
  Diagnostic d = makeDiag(Severity::Warning, "Top 연동", topFile, line, 0,
                          "연접 분해: " + issue.message, issue.hint);
  d.code = "vpe-top-concat";
  out.diagnostics.push_back(d);
}

}  // namespace

void applyConcatPorts(TopInstanceLink& link, const InstanceSymbol& inst,
                      const topconcat::DeclMap& decls,
                      const TopSlangRequest& req, TopSlangOutcome& out) {
  for (TopPortLink& p : link.ports) {
    if (p.topType != "concat") { continue; }
    const int width = portWidthOf(inst, p.portName);
    std::vector<topconcat::Issue> issues;
    topconcat::buildConcat(p.netName, p.portName, width, decls,
                           p.concatItems, issues);
    for (const topconcat::Issue& is : issues) {
      addConcatWarning(req, link.line, is, out);
    }
  }
}

}  // namespace topslang
}  // namespace vpe
#endif
