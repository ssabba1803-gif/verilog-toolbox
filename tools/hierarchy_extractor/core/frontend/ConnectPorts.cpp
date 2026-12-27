#include "ConnectCollector.h"
#include "ConnectRefs.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/PortSymbols.h>

namespace hv {
using namespace slang;
using namespace slang::ast;
namespace {

std::string dirText(ArgumentDirection d) {
  if (d == ArgumentDirection::Out) { return "Output"; }
  if (d == ArgumentDirection::InOut) { return "Inout"; }
  if (d == ArgumentDirection::Ref) { return "Inout"; }
  return "Input";
}
}  // namespace

void ConnCollector::visitInstance(const InstanceSymbol& inst) {
  const std::string instPath(inst.getHierarchicalPath());
  const std::string modName(inst.getDefinition().name);
  for (const Symbol* ps : inst.body.getPortList()) {
    if (ps->kind == SymbolKind::Port) {
      addPort(inst, instPath, modName, ps->as<PortSymbol>());
      continue;
    }
    if (ps->kind == SymbolKind::MultiPort) {
      for (const PortSymbol* p : ps->as<MultiPortSymbol>().ports) {
        addPort(inst, instPath, modName, *p);
      }
    }
  }
}

void ConnCollector::addPort(const InstanceSymbol& inst,
                            const std::string& instPath,
                            const std::string& modName,
                            const PortSymbol& port) {
  const Symbol* internal = port.internalSymbol;
  if (internal == nullptr) { return; }
  const std::string intPath = internal->getHierarchicalPath();
  const std::string kind = internal->kind == SymbolKind::Net ? "wire" : "reg";
  const int w = static_cast<int>(port.getType().getBitWidth());
  addNetRecord(intPath, w, kind, port.location);
  RawConnPort rp;
  rp.port.instance = instPath;
  rp.port.module = modName;
  rp.port.file = relFile(port.location);
  rp.port.line = static_cast<int>(sm.getLineNumber(port.location));
  rp.port.port = std::string(port.name);
  rp.port.direction = dirText(port.direction);
  if (&inst == &top) {
    rp.netKey = intPath;
    raw.ports.push_back(rp);
    return;
  }
  const PortConnection* pc = inst.getPortConnection(port);
  const Expression* expr = pc != nullptr ? pc->getExpression() : nullptr;
  if (expr == nullptr) { return; }
  std::vector<ConnRef> refs;
  collectConnRefs(*expr, refs);
  for (const ConnRef& ref : refs) {
    RawConnPort child = rp;
    child.netKey = ref.symPath;
    child.port.slice = ref.slice;
    raw.ports.push_back(child);
    raw.unions.push_back({intPath, ref.symPath});
    addKey(ref.symPath);
  }
}

}  // namespace hv
#endif
