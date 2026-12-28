#pragma once
#include <gtest/gtest.h>
#include <filesystem>
#include <map>
#include <string>
#include "file_guard/PathUtil.h"
#include "file_guard/TextFile.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

namespace tlink {
namespace fs = std::filesystem;
using namespace vpe;

inline fs::path freshDir(const std::string& name) {
  fs::path d = fs::temp_directory_path() / name;
  fs::remove_all(d);
  fs::create_directories(d);
  return d;
}

inline std::string writeFile(const fs::path& p, const std::string& t) {
  fs::create_directories(p.parent_path());
  const std::string path = vpe::pathToUtf8(p);
  writeAllBytes(path, t);
  return path;
}

inline ExtractResult runTop(
    const std::string& input, const std::string& top, const fs::path& dir,
    const std::map<std::string, std::string>& pick = {}) {
  ExtractConfig cfg;
  cfg.inputFiles = {input};
  cfg.allowSvExtension = true;
  cfg.topFile = top;
  cfg.topInstanceChoice = pick;
  SlangFrontend fe;
  return analyzeInputs(cfg, fe, (dir / "tmp").string());
}

inline const PortInfo* portOf(const ExtractResult& r,
                              const std::string& name) {
  for (const ModuleInfo& m : r.modules) {
    for (const PortInfo& p : m.ports) {
      if (p.name == name) { return &p; }
    }
  }
  return nullptr;
}

inline const Diagnostic* diagOf(const ExtractResult& r,
                                const std::string& code) {
  for (const Diagnostic& d : r.diagnostics) {
    if (d.code == code) { return &d; }
  }
  return nullptr;
}
}  // namespace tlink
