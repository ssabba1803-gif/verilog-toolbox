#pragma once
#include <chrono>
#include "../scan/FolderScanner.h"
#include "../types/ProgressTypes.h"
#include "../types/ResultTypes.h"

namespace hv {

// LoadProgress에 경과 시간·찾은 파일 수를 채워 UI 콜백으로 내보낸다.
class ProgressEmitter {
 public:
  ProgressEmitter(const ExtractCallbacks& cb,
                  std::chrono::steady_clock::time_point t0);
  void startScan();
  ScanHooks scanHooks();
  void scanned(const ScannedFiles& s);
  void post(ProgressStage stage, const std::string& detail,
            int modules = 0, int instances = 0, int sigCount = 0);
  void emitDone(const HierarchyResult& r, const ScannedFiles& s);
  bool cancelled() const { return cb_.cancelled(); }
  double elapsedMs() const;
  const ExtractCallbacks& callbacks() const { return relayed_; }

 private:
  void forward(const LoadProgress& p);

  const ExtractCallbacks& cb_;
  std::chrono::steady_clock::time_point t0_;
  ExtractCallbacks relayed_;
  int filesFound_ = 0;
  int sources_ = 0;
  int headers_ = 0;
  int modules_ = 0;
  int instances_ = 0;
  int signals_ = 0;
};

}  // namespace hv
