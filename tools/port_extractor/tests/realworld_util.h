#pragma once
#include <gtest/gtest.h>
#include <QDir>
#include <QTemporaryDir>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "file_guard/PathUtil.h"
#include "file_guard/TextFile.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"

namespace rw {
namespace fs = std::filesystem;
using namespace vpe;

// QTemporaryDir가 만든 고유 임시 폴더를 테스트가 끝날 때까지 유지한다.
inline fs::path freshDir(const std::string& name) {
  static std::mutex mu;
  static std::vector<std::unique_ptr<QTemporaryDir>> keep;
  std::lock_guard<std::mutex> lk(mu);
  const QString tmpl = QDir::tempPath() + "/" +
      QString::fromStdString(name) + "_XXXXXX";
  auto dir = std::make_unique<QTemporaryDir>(tmpl);
  const QString path = dir->isValid() ? dir->path() : QDir::tempPath();
  keep.push_back(std::move(dir));
  return vpe::pathFromUtf8(path.toUtf8().toStdString());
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
