#ifdef VPE_HAS_SLANG
#include <string>
#include "TopLinkLogicInternal.h"
#include <slang/ast/TimingControl.h>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/syntax/AllSyntax.h>
#include <slang/syntax/SyntaxPrinter.h>

namespace vpe {
namespace toplogic {
using namespace slang::ast;
namespace {

std::string exprTextOf(const Expression& e) {
  if (e.syntax != nullptr) {
    slang::syntax::SyntaxPrinter p;
    p.setIncludeTrivia(false);
    p.setIncludeComments(false);
    p.print(*e.syntax);
    return p.str();
  }
  const Symbol* sym = e.getSymbolReference();
  return sym != nullptr ? std::string(sym->name) : std::string();
}

std::string edgeText(EdgeKind e) {
  if (e == EdgeKind::PosEdge) { return "posedge "; }
  if (e == EdgeKind::NegEdge) { return "negedge "; }
  if (e == EdgeKind::BothEdges) { return "edge "; }
  return "";
}

std::string eventText(const TimingControl& tc);

std::string signalEventText(const SignalEventControl& ev) {
  const std::string out = edgeText(ev.edge) + exprTextOf(ev.expr);
  if (ev.iffCondition == nullptr) { return out; }
  return out + " iff " + exprTextOf(*ev.iffCondition);
}

std::string listText(const EventListControl& list) {
  std::string out;
  for (const TimingControl* ev : list.events) {
    if (ev == nullptr) { continue; }
    const std::string part = eventText(*ev);
    if (part.empty()) { continue; }
    if (!out.empty()) { out += " or "; }
    out += part;
  }
  return out;
}

// slang 타이밍 제어(SignalEvent/EventList/ImplicitEvent)에서 헤더를 만든다.
std::string eventText(const TimingControl& tc) {
  if (tc.kind == TimingControlKind::SignalEvent) {
    return signalEventText(tc.as<SignalEventControl>());
  }
  if (tc.kind == TimingControlKind::ImplicitEvent) { return "*"; }
  if (tc.kind != TimingControlKind::EventList) { return ""; }
  return listText(tc.as<EventListControl>());
}

std::string timedHead(const TimingControl& tc) {
  const std::string ev = eventText(tc);
  if (ev == "*") { return "always @*"; }
  if (!ev.empty()) { return "always @(" + ev + ")"; }
  return "";
}
}  // namespace

std::string alwaysHeadOf(const ProceduralBlockSymbol& blk) {
  if (blk.procedureKind == ProceduralBlockKind::AlwaysComb) {
    return "always_comb";
  }
  if (blk.procedureKind == ProceduralBlockKind::AlwaysLatch) {
    return "always_latch";
  }
  const Statement& body = blk.getBody();
  const std::string timed =
      body.kind == StatementKind::Timed
          ? timedHead(body.as<TimedStatement>().timing) : std::string();
  if (!timed.empty()) { return timed; }
  if (blk.procedureKind == ProceduralBlockKind::AlwaysFF) {
    return "always_ff";
  }
  return "always";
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
#endif  // VPE_HAS_SLANG
