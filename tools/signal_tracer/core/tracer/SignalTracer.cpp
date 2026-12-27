#include "SignalTracer.h"
#include <chrono>
#include "GraphIndex.h"

namespace sig {
namespace {

double msBetween(std::chrono::steady_clock::time_point a,
                 std::chrono::steady_clock::time_point b) {
  return std::chrono::duration<double, std::milli>(b - a).count();
}

}  // namespace

TraceResult traceSignal(const DesignGraph& g, const std::string& signal) {
  GraphIndex idx(g);
  return idx.trace(signal);
}

BatchResult traceSignals(const DesignGraph& g,
                         const std::vector<std::string>& names) {
  BatchResult batch;
  auto t0 = std::chrono::steady_clock::now();
  GraphIndex idx(g);
  auto t1 = std::chrono::steady_clock::now();
  batch.indexBuildMs = msBetween(t0, t1);
  for (const std::string& s : names) {
    batch.results.push_back(idx.trace(s));
  }
  auto t2 = std::chrono::steady_clock::now();
  batch.traceMs = msBetween(t1, t2);
  return batch;
}

}  // namespace sig
