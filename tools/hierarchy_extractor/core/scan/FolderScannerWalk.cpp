#include "FolderScannerInternal.h"
#include "PathUtil.h"

namespace hv {
namespace detail {
namespace {

bool isDirPath(const std::string& p) {
  std::error_code ec;
  return fs::is_directory(p, ec);
}

bool hiddenDirOf(const fs::directory_entry& entry, std::error_code& ec) {
  const std::string name = entry.path().filename().string();
  return entry.is_directory(ec) && name.rfind(".", 0) == 0;
}

}  // namespace

void walkFolder(const std::string& absDir, const ScanConfig& cfg,
                ScannedFiles& out) {
  std::error_code ec;
  fs::recursive_directory_iterator it(
      fs::path(absDir), fs::directory_options::skip_permission_denied, ec);
  const fs::recursive_directory_iterator end;
  while (!ec && it != end) {
    const fs::directory_entry& entry = *it;
    if (hiddenDirOf(entry, ec)) {
      it.disable_recursion_pending();
      it.increment(ec);
      continue;
    }
    if (entry.is_regular_file(ec)) {
      classifyPath(slashPath(entry.path().generic_string()), cfg, out);
    }
    it.increment(ec);
  }
}

bool handleInput(const std::string& absPath, const ScanConfig& cfg,
                 ScannedFiles& out, std::string& err) {
  if (isDirPath(absPath)) { walkFolder(absPath, cfg, out); return true; }
  if (isFilelistExt(absPath)) {
    return handleFilelist(absPath, cfg, out, err);
  }
  classifyPath(absPath, cfg, out);
  return true;
}

}  // namespace detail
}  // namespace hv
