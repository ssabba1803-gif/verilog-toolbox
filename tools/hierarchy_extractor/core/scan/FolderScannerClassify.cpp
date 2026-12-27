#include "FolderScannerInternal.h"
#include "Glob.h"
#include "PathUtil.h"

namespace hv {
namespace detail {

void addUniquePath(std::vector<std::string>& v, const std::string& s) {
  for (const std::string& x : v) {
    if (x == s) { return; }
  }
  v.push_back(s);
}

void addIncludeDirFor(ScannedFiles& out, const std::string& fileAbs) {
  const fs::path p(fileAbs);
  const fs::path parent =
      p.has_parent_path() ? p.parent_path() : fs::path(".");
  addUniquePath(out.includeDirs, slashPath(parent.generic_string()));
}

void classifyPath(const std::string& absPath, const ScanConfig& cfg,
                  ScannedFiles& out) {
  const std::string rel = makeRelative(absPath, out.rootDir);
  if (isExcluded(rel, cfg.excludes)) {
    out.excludedFiles.push_back(absPath);
    return;
  }
  if (isSourceExt(absPath)) {
    out.sources.push_back(absPath);
    return;
  }
  if (isHeaderExt(absPath)) {
    out.headers.push_back(absPath);
    addIncludeDirFor(out, absPath);
  }
}

}  // namespace detail
}  // namespace hv
