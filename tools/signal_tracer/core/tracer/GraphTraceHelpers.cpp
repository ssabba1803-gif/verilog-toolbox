#include "GraphTraceHelpers.h"
#include <chrono>

namespace sig {
namespace {

std::string roleNote(TraceRole role, bool fullBus) {
  if (role == TraceRole::Driver) { return "출력 구동"; }
  if (role == TraceRole::TopIn) { return "외부 입력"; }
  if (role == TraceRole::TopOut) { return "외부 출력"; }
  return fullBus ? "전체 버스" : "비트 슬라이스";
}

}  // namespace

double steadyNowMs() {
  using namespace std::chrono;
  return duration<double, std::milli>(
             steady_clock::now().time_since_epoch()).count();
}

TraceNode makeTraceNode(const PortEndpoint& ep, TraceRole role,
                        const SliceRange& epR, const SliceRange& req,
                        const std::string& net, int netWidth) {
  TraceNode n;
  n.role = role;
  n.instance = ep.instance;
  n.module = ep.module;
  n.file = ep.file;
  n.line = ep.line;
  n.port = ep.port;
  n.slice = netWidth == 1 ? std::string() : epR.text();
  n.width = epR.width();
  n.fullBus = epR.covers(req);
  n.topNet = net;
  n.note = roleNote(role, n.fullBus);
  if (netWidth == 1) { n.width = 1; }
  return n;
}

void pushTraceNode(TraceResult& out, const TraceNode& n) {
  if (n.role == TraceRole::Driver) { out.drivers.push_back(n); return; }
  if (n.role == TraceRole::TopIn) { out.topIns.push_back(n); return; }
  if (n.role == TraceRole::TopOut) { out.topOuts.push_back(n); return; }
  out.loads.push_back(n);
}

}  // namespace sig
