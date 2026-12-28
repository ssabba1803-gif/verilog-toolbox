#include "FolderScanner.h"
#include "FolderScannerInternal.h"
#include "PathUtil.h"
#include <algorithm>
#include <chrono>

namespace hv {
namespace {

bool isDirPath(const std::string& p) {
  std::error_code ec;
  return fs::is_directory(pathFromUtf8(p), ec);
}

void sortUnique(std::vector<std::string>& v) {
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
}

std::string pickRoot(const std::vector<std::string>& absInputs) {
  for (const std::string& p : absInputs) {
    if (isDirPath(p)) { return p; }
  }
  if (absInputs.empty()) { return ""; }
  return pathToUtf8(pathFromUtf8(absInputs[0]).parent_path());
}

bool normalizeInputs(const std::vector<std::string>& inputs,
                     std::vector<std::string>& out, std::string& err) {
  for (const std::string& raw : inputs) {
    const fs::path native = pathFromUtf8(raw);
    const std::string abs = normalizeAbs(native);
    std::error_code ec;
    if (!fs::exists(pathFromUtf8(abs), ec)) {
      err = "입력 경로를 찾을 수 없습니다: " + raw;
      return false;
    }
    out.push_back(abs);
  }
  return !out.empty() ? true : (err = "입력 경로가 없습니다.", false);
}

}  // namespace

bool scanInputs(const ScanConfig& cfg, ScannedFiles& out,
                std::string& err, const ScanHooks* hooks) {
  out = ScannedFiles{};
  out.defines = cfg.defines;
  detail::ScanState state;
  state.hooks = hooks;
  state.lastEmit = std::chrono::steady_clock::now();
  std::vector<std::string> absInputs;
  if (!normalizeInputs(cfg.inputs, absInputs, err)) { return false; }
  out.rootDir = pickRoot(absInputs);
  for (const std::string& abs : absInputs) {
    const bool ok = detail::handleInput(abs, cfg, out, err, state);
    if (!ok) { return false; }
    if (out.cancelled) { return true; }
  }
  for (const std::string& inc : cfg.extraIncludeDirs) {
    out.includeDirs.push_back(normalizeAbs(inc));
  }
  sortUnique(out.sources);
  sortUnique(out.headers);
  sortUnique(out.excludedFiles);
  sortUnique(out.includeDirs);
  return true;
}

}  // namespace hv
