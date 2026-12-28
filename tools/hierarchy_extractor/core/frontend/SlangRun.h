#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/ConnectTypes.h"
#include "../types/HierarchyTypes.h"
#include "../types/ProgressTypes.h"

namespace hv {

struct SlangInput {
  std::vector<std::string> sourceFiles;  // absolute normalized
  std::vector<std::string> includeDirs;  // absolute normalized
  std::vector<std::string> defines;      // "NAME" or "NAME=VALUE"
  std::string topModule;                 // requested top or empty (auto)
  std::string rootDir;                   // for relative report paths
  bool collectConnections = true;        // false면 연결·넷 수집 생략
};

struct SlangOutput {
  bool ok = false;
  bool cancelled = false;
  bool connectReady = false;
  std::string fatalError;
  std::string selectedTop;
  std::vector<std::string> topCandidates;
  std::vector<int> topCandidateInstances;
  std::vector<HierarchyNode> nodes;
  std::vector<DiagnosticItem> diagnostics;
  std::vector<ModuleDef> moduleDefs;
  std::vector<std::string> duplicateModules;
  std::vector<std::string> undefinedModules;
  std::map<std::string, int> moduleInstanceCounts;
  ConnectGraph connect;
};

SlangOutput runSlang(const SlangInput& input,
                     const ExtractCallbacks* cb = nullptr);

}  // namespace hv
