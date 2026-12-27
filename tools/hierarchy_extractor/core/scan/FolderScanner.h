#pragma once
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
};

bool scanInputs(const ScanConfig& cfg, ScannedFiles& out,
                std::string& err);

}  // namespace hv
