#pragma once
#include <chrono>
#include "FolderScanner.h"

namespace hv {
namespace detail {

// 스캔 한 번 동안 진행 보고 간격과 취소 확인 횟수를 기억한다.
struct ScanState {
  const ScanHooks* hooks = nullptr;
  std::chrono::steady_clock::time_point lastEmit;
  int lastCount = 0;
  int steps = 0;
};

bool scanCancelled(const ScanState& state);
void maybeReportScan(ScannedFiles& out, ScanState& state);
bool handleInput(const std::string& absPath, const ScanConfig& cfg,
                 ScannedFiles& out, std::string& err, ScanState& state);
bool walkFolder(const std::string& absDir, const ScanConfig& cfg,
                ScannedFiles& out, std::string& err, ScanState& state);
void classifyPath(const std::string& absPath, const ScanConfig& cfg,
                  ScannedFiles& out);
bool handleFilelist(const std::string& absPath, const ScanConfig& cfg,
                    ScannedFiles& out, std::string& err, ScanState& state);
void addUniquePath(std::vector<std::string>& v, const std::string& s);
void addIncludeDirFor(ScannedFiles& out, const std::string& fileAbs);

}  // namespace detail
}  // namespace hv
