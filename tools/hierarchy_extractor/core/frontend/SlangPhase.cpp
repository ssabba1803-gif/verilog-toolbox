#include "SlangPhase.h"

namespace hv {

bool slangCancelled(const ExtractCallbacks* cb) {
  return cb != nullptr && cb->isCancelled && cb->isCancelled();
}

void slangPhase(const ExtractCallbacks* cb, ProgressStage stage,
                const std::string& detail, int modules, int instances) {
  if (cb == nullptr || !cb->onProgress) { return; }
  LoadProgress p;
  p.stage = stage;
  p.detail = detail;
  p.moduleCount = modules;
  p.instanceCount = instances;
  cb->onProgress(p);
}

void slangNodes(const ExtractCallbacks* cb, int instances) {
  slangPhase(cb, ProgressStage::Index, "인스턴스 계층 수집 중", 0,
             instances);
}

}  // namespace hv
