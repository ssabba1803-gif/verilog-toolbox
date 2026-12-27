#include "GraphIndex.h"
#include "GraphTraceHelpers.h"
#include "SignalQuery.h"

namespace sig {

// 한 넷에 붙은 끝점을 역할별로 나누고 요청 범위와 겹치는 것만 담는다.
void GraphIndex::addEndpoints(const std::string& net, SliceRange req,
                              TraceResult& out) const {
  auto it = byNet_.find(net);
  if (it == byNet_.end()) { return; }
  int nw = netWidth(net);
  SliceRange full{true, nw - 1, 0};
  for (size_t idx : it->second) {
    const PortEndpoint& ep = g_.endpoints[idx];
    SliceRange epR = ep.slice.empty() ? full : parseSlice(ep.slice);
    if (!epR.present) { epR = full; }
    if (!epR.overlaps(req)) { continue; }
    bool isTop = ep.instance == g_.topName;
    bool outDir = ep.direction == PortDir::Output;
    TraceRole role = outDir ? (isTop ? TraceRole::TopOut : TraceRole::Driver)
                            : (isTop ? TraceRole::TopIn : TraceRole::Load);
    pushTraceNode(out, makeTraceNode(ep, role, epR, req, net, nw));
  }
}

TraceResult GraphIndex::trace(const std::string& signal) const {
  double t0 = steadyNowMs();
  TraceResult res;
  res.request = signal;
  res.topName = g_.topName;
  SignalQuery q = parseSignalQuery(signal);
  res.signal = q.name;
  res.ok = q.ok;
  if (!q.ok) {
    res.warnings.push_back("신호 형식 오류: " + signal);
    res.elapsedMs = steadyNowMs() - t0;
    return res;
  }
  const std::string key = resolveName(q.name);
  res.wires = collectWires(key);
  int nw = netWidth(key);
  res.netWidth = nw;
  SliceRange req = q.slice.present ? q.slice : SliceRange{true, nw - 1, 0};
  res.width = req.width();
  res.sliceText = (nw <= 1 && !q.slice.present) ? std::string() : req.text();
  bool found = findNet(key) != nullptr || byNet_.count(key) > 0;
  for (const std::string& w : res.wires) {
    addEndpoints(w, req, res);
  }
  bool hasAny = !res.drivers.empty() || !res.topIns.empty() ||
                !res.loads.empty() || !res.topOuts.empty();
  res.found = found || hasAny;
  if (!res.found) {
    res.warnings.push_back("신호를 찾지 못함: " + res.signal);
  } else if (q.slice.present && req.msb >= nw) {
    res.warnings.push_back("요청 비트 범위가 신호 폭(" +
                           std::to_string(nw) + "비트)을 넘습니다.");
  }
  if (res.found && res.drivers.empty() && res.topIns.empty()) {
    res.warnings.push_back("Driver 0건 — 구동원 미검출");
  }
  if (res.drivers.size() > 1) {
    res.warnings.push_back("Driver " + std::to_string(res.drivers.size()) +
                           "건 — 다중 구동 의심");
  }
  if (res.found && res.loads.empty() && res.topOuts.empty()) {
    res.warnings.push_back("Load 0건 — 소비처 없음");
  }
  res.elapsedMs = steadyNowMs() - t0;
  return res;
}

}  // namespace sig
