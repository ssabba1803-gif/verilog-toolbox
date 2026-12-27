#pragma once
#include "SlangRun.h"
#include "../types/ConnectTypes.h"

namespace hv {

struct RunOnceResult {
  std::string fatalError;
  std::string selectedTop;
  std::vector<std::string> candidates;
  std::vector<HierarchyNode> nodes;
  std::vector<DiagnosticItem> diagnostics;
  std::vector<ModuleDef> moduleDefs;
  std::vector<std::string> duplicateModules;
  std::vector<std::string> undefinedModules;
  std::map<std::string, int> counts;
  ConnectGraph connect;
};

RunOnceResult runSlangOnce(const SlangInput& input,
                           const std::string& wantTop, bool forceTop);

}  // namespace hv
