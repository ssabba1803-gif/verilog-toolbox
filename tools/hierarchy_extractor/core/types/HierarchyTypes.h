#pragma once
#include <cstdint>
#include <string>

namespace hv {

// One elaborated module instance (or unresolved blackbox instance).
struct HierarchyNode {
  int depth = 0;
  std::string fullPath;
  std::string moduleName;
  std::string instanceName;
  std::string parent;
  std::string sourceFile;  // definition file (blackbox: instantiation)
  int sourceLine = 0;
  int portCount = 0;
  int childCount = 0;
  bool blackbox = false;
};

struct DiagnosticItem {
  std::string severity;  // "ERROR" or "WARN"
  std::string code;
  std::string file;
  int line = 0;
  int column = 0;
  std::string message;
};

struct UnconnectedFile {
  std::string path;
  std::string modules;
  std::string reason;
  uint64_t sizeBytes = 0;
  std::string mtime;
};

struct ModuleDef {
  std::string name;
  std::string file;
  int line = 0;
  bool duplicate = false;
};

}  // namespace hv
