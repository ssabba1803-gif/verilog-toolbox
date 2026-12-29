#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>
#include "TopLinkLogicInternal.h"
#include "../validator/DiagnosticMapper.h"

namespace vpe {
namespace toplogic {
namespace {
std::string driverLocText(const Finding& f) {
  if (f.kind == "assign") { return "assign " + locRangeText(f); }
  return f.headText + " " + locRangeText(f);
}
std::string joinDrivers(const std::vector<const Finding*>& ds) {
  std::string out;
  for (size_t i = 0; i < ds.size() && i < 3u; ++i) {
    if (i > 0) { out += ", "; }
    out += driverLocText(*ds[i]);
  }
  return out;
}
bool isTopPort(const Db& db, const std::string& path) {
  for (const std::string& p : db.topPorts) {
    if (p == path) { return true; }
  }
  return false;
}
bool drivenByInst(const NetList& all, const Finding& f) {
  for (const topdetail::InstanceNets& inst : all) {
    for (const topdetail::PortNets& p : inst.ports) {
      if (p.direction != "output") { continue; }
      for (const topdetail::NetRef& r : p.refs) {
        if (r.symPath != f.symPath) { continue; }
        if (r.lo < 0 || f.lo < 0) { return true; }
        if (r.lo <= f.hi && f.lo <= r.hi) { return true; }
      }
    }
  }
  return false;
}

void addDiag(TopSlangOutcome& out, const Finding& at, const std::string& code,
             const std::string& msg, const std::string& hint) {
  Diagnostic d = makeDiag(Severity::Warning, "Top 연동", at.file, at.line,
                          0, msg, hint);
  d.code = code;
  out.diagnostics.push_back(d);
}

void maybeUndriven(const Db& db, const NetList& all,
                   const std::vector<const Finding*>& reads,
                   TopSlangOutcome& out) {
  const Finding& r = *reads.front();
  if (isTopPort(db, r.symPath)) { return; }
  if (drivenByInst(all, r)) { return; }
  addDiag(out, r, "vpe-top-logic-undriven",
      "넷 '" + r.netName + "'를 읽기만 하고 구동하는 곳이 없습니다: " +
          readOnlyNote(r).substr(std::string("점검해 보세요: ").size()),
      "이 넷을 구동하는 Top 포트·서브모듈 output·assign을 확인하세요");
}

}  // namespace

void addLogicWarnings(const Db& db, const NetList& all,
                      TopSlangOutcome& out) {
  for (const auto& kv : db.byPath) {
    std::vector<const Finding*> drivers;
    std::vector<const Finding*> reads;
    for (const Finding& f : kv.second) {
      if (f.kind == "read") {
        reads.push_back(&f);
        continue;
      }
      drivers.push_back(&f);
    }
    if (drivers.size() >= 2) {
      const Finding& first = *drivers.front();
      addDiag(out, first, "vpe-top-logic-multidriver",
          "넷 '" + first.netName + "'를 여러 곳에서 구동합니다: " +
              joinDrivers(drivers),
          "구동자는 하나여야 합니다. 겹치는 assign/always를 확인하세요");
    }
    if (drivers.empty() && !reads.empty()) {
      maybeUndriven(db, all, reads, out);
    }
  }
}

}  // namespace toplogic
}  // namespace vpe
#endif  // VPE_HAS_SLANG
