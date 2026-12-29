#include "FolderScannerInternal.h"
#include "PathUtil.h"

namespace hv {
namespace detail {
namespace {

bool walkIsDirPath(const std::string& p) {
  std::error_code ec;
  return fs::is_directory(pathFromUtf8(p), ec);
}

bool walkHiddenDirOf(const fs::directory_entry& entry, std::error_code& ec) {
  const std::string name = pathToUtf8(entry.path().filename());
  return entry.is_directory(ec) && name.rfind(".", 0) == 0;
}

}  // namespace

bool walkFolder(const std::string& absDir, const ScanConfig& cfg,
                ScannedFiles& out, std::string& err, ScanState& state) {
  std::error_code ec;
  fs::recursive_directory_iterator it(
      pathFromUtf8(absDir), fs::directory_options::skip_permission_denied,
      ec);
  if (ec) {
    err = "폴더를 읽을 수 없습니다: " + absDir;
    return false;
  }
  const fs::recursive_directory_iterator end;
  while (it != end) {
    const fs::directory_entry& entry = *it;
    if (((++state.steps) & 255) == 0 && scanCancelled(state)) {
      out.cancelled = true;
      return true;
    }
    std::error_code entryEc;
    const bool hidden = walkHiddenDirOf(entry, entryEc);
    if (hidden) {
      it.disable_recursion_pending();
    } else if (entry.is_regular_file(entryEc)) {
      classifyPath(pathToUtf8(entry.path()), cfg, out);
      maybeReportScan(out, state);
    }
    it.increment(ec);
    if (ec) {
      err = "폴더를 읽지 못했습니다: " + absDir;
      return false;
    }
  }
  return true;
}

bool handleInput(const std::string& absPath, const ScanConfig& cfg,
                 ScannedFiles& out, std::string& err, ScanState& state) {
  if (walkIsDirPath(absPath)) {
    return walkFolder(absPath, cfg, out, err, state);
  }
  if (isFilelistExt(absPath)) {
    return handleFilelist(absPath, cfg, out, err, state);
  }
  classifyPath(absPath, cfg, out);
  maybeReportScan(out, state);
  return true;
}

}  // namespace detail
}  // namespace hv
