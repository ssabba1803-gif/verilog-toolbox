#include <cctype>
#include <string>
#include "TopLinkLogicInternal.h"
#include <slang/ast/TimingControl.h>
#include <slang/ast/symbols/PortSymbols.h>

namespace vpe {
namespace toplogic {
using namespace slang::ast;

std::string alwaysHeadOf(const std::string& line) {
  const size_t at = line.find('@');
  if (at == std::string::npos) { return "always"; }
  const size_t open = line.find('(', at);
  if (open == std::string::npos) {
    size_t e = at + 1;
    while (e < line.size() &&
           std::isspace(static_cast<unsigned char>(line[e]))) {
      ++e;
    }
    return "always @*";
  }
  const size_t close = line.find(')', open);
  if (close == std::string::npos) { return "always"; }
  return "always " + line.substr(at, close - at + 1);
}

bool timingHasEdge(const slang::ast::TimingControl* tc) {
  if (tc == nullptr) { return false; }
  using namespace slang::ast;
  if (tc->kind == TimingControlKind::SignalEvent) {
    const auto& ev = tc->as<SignalEventControl>();
    return ev.edge != EdgeKind::None;
  }
  if (tc->kind != TimingControlKind::EventList) { return false; }
  const auto& list = tc->as<EventListControl>();
  for (const TimingControl* ev : list.events) {
    if (timingHasEdge(ev)) { return true; }
  }
  return false;
}

bool bodyHasEdge(const Statement& body) {
  if (body.kind != StatementKind::Timed) { return false; }
  return timingHasEdge(&body.as<TimedStatement>().timing);
}

std::string blockKindOf(const ProceduralBlockSymbol& blk) {
  const ProceduralBlockKind k = blk.procedureKind;
  if (k == ProceduralBlockKind::AlwaysFF) { return "ff"; }
  if (k == ProceduralBlockKind::AlwaysComb ||
      k == ProceduralBlockKind::AlwaysLatch) {
    return "comb";
  }
  if (k != ProceduralBlockKind::Always) { return ""; }
  return bodyHasEdge(blk.getBody()) ? "ff" : "comb";
}

void collectTopPorts(const InstanceSymbol& root, Db& db,
                  const std::string& rootPath) {
  for (const Symbol* ps : root.body.getPortList()) {
    if (ps->kind != SymbolKind::Port) { continue; }
    const PortSymbol& p = ps->as<PortSymbol>();
    if (p.internalSymbol != nullptr) {
      db.topPorts.push_back(p.internalSymbol->getHierarchicalPath());
      continue;
    }
    db.topPorts.push_back(rootPath + "." + std::string(p.name));
  }
}


}  // namespace toplogic
}  // namespace vpe
