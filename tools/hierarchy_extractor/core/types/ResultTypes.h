#pragma once
#include <map>
#include <string>
#include <vector>
#include "ConnectTypes.h"
#include "HierarchyTypes.h"

namespace hv {

struct HierarchyResult {
  bool ok = false;
  std::string fatalError;
  std::string rootDir;
  std::string selectedTop;
  std::vector<std::string> topCandidates;
  std::vector<HierarchyNode> nodes;
  std::vector<DiagnosticItem> diagnostics;
  std::vector<UnconnectedFile> unconnected;
  std::vector<ModuleDef> moduleDefs;
  std::vector<std::string> duplicateModules;
  std::vector<std::string> undefinedModules;
  std::vector<std::string> unusedModules;
  std::map<std::string, int> moduleInstanceCounts;
  std::vector<std::string> sourceFiles;
  std::vector<std::string> headerFiles;
  std::vector<std::string> includeDirs;
  std::vector<std::string> usedFiles;
  std::vector<std::string> usedHeaders;
  ConnectGraph connect;  // Signal Tracer 공유 캐시(포트 연결·넷·별칭)
  int maxDepth = 0;
  double elapsedMs = 0.0;
};

struct SyntaxReport {
  bool ok = false;
  std::string fatalError;
  std::string rootDir;
  int filesChecked = 0;
  int errorCount = 0;
  int warningCount = 0;
  double elapsedMs = 0.0;
  std::vector<DiagnosticItem> diagnostics;
  std::vector<std::string> cleanFiles;
  std::vector<std::string> undefinedModules;
  std::vector<std::string> checkedFiles;
  std::string text;
};

}  // namespace hv
