#pragma once
#include "SlangRun.h"
#include "../types/ConnectTypes.h"

namespace hv {

struct RunOnceResult {
  std::string fatalError;
  std::string selectedTop;
  std::vector<std::string> candidates;
  std::vector<int> candidateCounts;
  std::vector<HierarchyNode> nodes;
  std::vector<DiagnosticItem> diagnostics;
  std::vector<ModuleDef> moduleDefs;
  std::vector<std::string> duplicateModules;
  std::vector<std::string> undefinedModules;
  std::map<std::string, int> counts;
  ConnectGraph connect;
  bool cancelled = false;
  bool connectReady = false;
};

RunOnceResult runSlangOnce(const SlangInput& input,
                           const std::string& wantTop, bool forceTop,
                           const ExtractCallbacks* cb = nullptr);

}  // namespace hv
