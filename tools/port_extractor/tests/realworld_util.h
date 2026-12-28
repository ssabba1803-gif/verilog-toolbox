#pragma once
#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include "file_guard/PathUtil.h"
#include "file_guard/TextFile.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

namespace rw {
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

inline ExtractResult runOne(const std::string& path, const fs::path& tmp) {
  vpe::ExtractConfig cfg;
  cfg.inputFiles = {path};
  cfg.allowSvExtension = true;
  vpe::SlangFrontend fe;
  return vpe::analyzeInputs(cfg, fe, tmp.string());
}

inline const vpe::Diagnostic* findDiag(const vpe::ExtractResult& r,
                                       const std::string& code) {
  for (const vpe::Diagnostic& d : r.diagnostics) {
    if (d.code == code) { return &d; }
  }
  return nullptr;
}

inline int widthOf(const vpe::ExtractResult& r, const std::string& name) {
  for (const vpe::ModuleInfo& m : r.modules) {
    for (const vpe::PortInfo& p : m.ports) {
      if (p.name == name) { return p.bitDepth; }
    }
  }
  return -1;
}
}  // namespace rw
