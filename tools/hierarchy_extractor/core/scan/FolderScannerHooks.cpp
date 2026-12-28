#include "FolderScannerInternal.h"
#include <chrono>

namespace hv {
namespace detail {

bool scanCancelled(const ScanState& state) {
  return state.hooks != nullptr && state.hooks->isCancelled &&
         state.hooks->isCancelled();
}

void maybeReportScan(ScannedFiles& out, ScanState& state) {
  if (state.hooks == nullptr || !state.hooks->onFile) { return; }
  const int count =
      static_cast<int>(out.sources.size() + out.headers.size());
  if (count == state.lastCount) { return; }
  const auto now = std::chrono::steady_clock::now();
  const auto gap = std::chrono::duration_cast<std::chrono::milliseconds>(
      now - state.lastEmit).count();
  if (gap < 40 && count - state.lastCount < 256) { return; }
  state.lastEmit = now;
  state.lastCount = count;
  state.hooks->onFile(count);
}

}  // namespace detail
}  // namespace hv
