#include "TopLinkConnect.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include <utility>
#include <vector>
#include <slang/ast/symbols/PortSymbols.h>

namespace vpe {
namespace topdetail {
using namespace slang;
using namespace slang::ast;

namespace {
std::string dirOf(ArgumentDirection d) {
  if (d == ArgumentDirection::Out) { return "output"; }
  if (d == ArgumentDirection::In) { return "input"; }
  return "inout";
}

std::string relPath(const std::string& full, const std::string& root) {
  const std::string prefix = root + ".";
  if (full.size() > prefix.size() &&
      full.compare(0, prefix.size(), prefix) == 0) {
    return full.substr(prefix.size());
  }
  return full;
}
}  // namespace

void collectInstanceNets(const InstanceSymbol& inst,
                         const std::string& rootPath,
                         const SourceManager& sm, InstanceNets& out) {
  out.path = relPath(std::string(inst.getHierarchicalPath()), rootPath);
  out.line = static_cast<int>(sm.getLineNumber(inst.location));
  for (const Symbol* ps : inst.body.getPortList()) {
    if (ps->kind != SymbolKind::Port) { continue; }
    const PortSymbol& port = ps->as<PortSymbol>();
    PortNets pn;
    pn.portName = std::string(port.name);
    pn.direction = dirOf(port.direction);
    const PortConnection* pc = inst.getPortConnection(port);
    const Expression* e = pc != nullptr ? pc->getExpression() : nullptr;
    if (e != nullptr) { collectConnRefs(*e, pn.refs); }
    out.ports.push_back(std::move(pn));
  }
}
}  // namespace topdetail
}  // namespace vpe
#endif
