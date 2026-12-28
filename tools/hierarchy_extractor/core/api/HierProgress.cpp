#include "HierProgress.h"
#include <algorithm>

namespace hv {
namespace {

double progressMsSince(std::chrono::steady_clock::time_point t0) {
  const auto now = std::chrono::steady_clock::now();
  return std::chrono::duration<double, std::milli>(now - t0).count();
}

void keepMax(int& dst, int v) {
  if (v > dst) { dst = v; }
}

}  // namespace

ProgressEmitter::ProgressEmitter(const ExtractCallbacks& cb,
                                 std::chrono::steady_clock::time_point t0)
    : cb_(cb), t0_(t0) {
  relayed_.isCancelled = cb_.isCancelled;
  relayed_.onProgress = [this](const LoadProgress& p) { forward(p); };
}

double ProgressEmitter::elapsedMs() const { return progressMsSince(t0_); }

void ProgressEmitter::forward(const LoadProgress& p) {
  LoadProgress q = p;
  q.elapsedMs = elapsedMs();
  q.filesFound = std::max(filesFound_, p.filesFound);
  q.sourceCount = sources_;
  q.headerCount = headers_;
  keepMax(modules_, p.moduleCount);
  keepMax(instances_, p.instanceCount);
  keepMax(signals_, p.signalCount);
  q.moduleCount = modules_;
  q.instanceCount = instances_;
  q.signalCount = signals_;
  cb_.report(q);
}

void ProgressEmitter::startScan() {
  post(ProgressStage::Scan, "폴더를 살펴보는 중");
}

ScanHooks ProgressEmitter::scanHooks() {
  ScanHooks hooks;
  hooks.isCancelled = cb_.isCancelled;
  hooks.onFile = [this](int found) {
    filesFound_ = found;
    post(ProgressStage::Scan, "Verilog 파일을 찾는 중");
  };
  return hooks;
}

void ProgressEmitter::scanned(const ScannedFiles& s) {
  sources_ = static_cast<int>(s.sources.size());
  headers_ = static_cast<int>(s.headers.size());
  filesFound_ = sources_ + headers_;
  post(ProgressStage::Scan, "스캔 완료");
}

void ProgressEmitter::post(ProgressStage stage, const std::string& detail,
                           int modules, int instances, int sigCount) {
  keepMax(modules_, modules);
  keepMax(instances_, instances);
  keepMax(signals_, sigCount);
  LoadProgress p;
  p.stage = stage;
  p.detail = detail;
  p.totalFiles = sources_;
  forward(p);
}

void ProgressEmitter::emitDone(const HierarchyResult& r,
                               const ScannedFiles& s) {
  sources_ = static_cast<int>(s.sources.size());
  headers_ = static_cast<int>(s.headers.size());
  filesFound_ = sources_ + headers_;
  modules_ = static_cast<int>(r.moduleDefs.size());
  instances_ = static_cast<int>(r.nodes.size());
  signals_ = static_cast<int>(r.connect.nets.size());
  LoadProgress p;
  p.stage = ProgressStage::Done;
  p.totalFiles = sources_;
  forward(p);
}

}  // namespace hv
