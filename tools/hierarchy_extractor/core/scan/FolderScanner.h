#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "../types/ScanConfig.h"

namespace hv {

struct ScannedFiles {
  std::vector<std::string> sources;        // absolute normalized
  std::vector<std::string> headers;        // absolute normalized
  std::vector<std::string> excludedFiles;  // matched exclude patterns
  std::vector<std::string> includeDirs;    // auto + filelist + extra
  std::map<std::string, std::string> defines;
  std::string rootDir;                     // absolute normalized
  bool cancelled = false;                  // 스캔 도중 취소됨
};

// 스캔 중 진행(찾은 파일 수)과 취소 확인을 위한 훅. 코어 스레드에서 불린다.
struct ScanHooks {
  std::function<void(int filesFound)> onFile;  // 40ms 간격으로 호출
  std::function<bool()> isCancelled;
};

bool scanInputs(const ScanConfig& cfg, ScannedFiles& out,
                std::string& err, const ScanHooks* hooks = nullptr);

}  // namespace hv
