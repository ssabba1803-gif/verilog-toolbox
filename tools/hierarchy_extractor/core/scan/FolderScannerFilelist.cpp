#include "FolderScannerInternal.h"
#include "FilelistParser.h"
#include "PathUtil.h"

namespace hv {
namespace detail {
namespace {

bool hiddenDirOf(const fs::directory_entry& entry, std::error_code& ec) {
  const std::string name = pathToUtf8(entry.path().filename());
  return entry.is_directory(ec) && name.rfind(".", 0) == 0;
}

bool isDirPath(const std::string& p) {
  std::error_code ec;
  return fs::is_directory(pathFromUtf8(p), ec);
}

void walkHeaderOnly(const std::string& absDir, const ScanConfig& cfg,
                    ScannedFiles& out, ScanState& state) {
  std::error_code ec;
  fs::recursive_directory_iterator it(
      pathFromUtf8(absDir), fs::directory_options::skip_permission_denied,
      ec);
  const fs::recursive_directory_iterator end;
  while (!ec && it != end) {
    const fs::directory_entry& entry = *it;
    if (((++state.steps) & 255) == 0 && scanCancelled(state)) {
      out.cancelled = true;
      return;
    }
    if (hiddenDirOf(entry, ec)) {
      it.disable_recursion_pending();
      it.increment(ec);
      continue;
    }
    const bool header =
        entry.is_regular_file(ec) && isHeaderExt(pathToUtf8(entry.path()));
    if (header) {
      classifyPath(pathToUtf8(entry.path()), cfg, out);
      maybeReportScan(out, state);
    }
    it.increment(ec);
  }
}

}  // namespace

bool handleFilelist(const std::string& absPath, const ScanConfig& cfg,
                    ScannedFiles& out, std::string& err, ScanState& state) {
  FilelistData data;
  if (!parseFilelist(absPath, data, err)) { return false; }
  for (const auto& kv : data.defines) {
    if (out.defines.count(kv.first) == 0) {
      out.defines[kv.first] = kv.second;
    }
  }
  for (const std::string& inc : data.includeDirs) {
    addUniquePath(out.includeDirs, inc);
  }
  const fs::path parent = pathFromUtf8(absPath).parent_path();
  walkHeaderOnly(pathToUtf8(parent), cfg, out, state);
  for (const std::string& f : data.files) {
    if (out.cancelled) { return true; }
    const bool dir = isDirPath(f);
    bool ok = true;
    if (dir) {
      ok = walkFolder(f, cfg, out, err, state);
    } else {
      classifyPath(f, cfg, out);
      maybeReportScan(out, state);
    }
    if (!ok) { return false; }
  }
  return true;
}

}  // namespace detail
}  // namespace hv
