#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/ConnectTypes.h"
#include "../types/HierarchyTypes.h"

namespace hv {

struct SlangInput {
  std::vector<std::string> sourceFiles;  // absolute normalized
  std::vector<std::string> includeDirs;  // absolute normalized
  std::vector<std::string> defines;      // "NAME" or "NAME=VALUE"
  std::string topModule;                 // requested top or empty (auto)
  std::string rootDir;                   // for relative report paths
};

struct SlangOutput {
  bool ok = false;
  std::string fatalError;
  std::string selectedTop;
  std::vector<std::string> topCandidates;
  std::vector<HierarchyNode> nodes;
  std::vector<DiagnosticItem> diagnostics;
  std::vector<ModuleDef> moduleDefs;
  std::vector<std::string> duplicateModules;
  std::vector<std::string> undefinedModules;
  std::map<std::string, int> moduleInstanceCounts;
  ConnectGraph connect;
};

SlangOutput runSlang(const SlangInput& input);

}  // namespace hv
