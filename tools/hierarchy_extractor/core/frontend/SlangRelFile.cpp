#include "SlangPath.h"
#ifdef HIER_HAS_SLANG
#include "scan/PathUtil.h"

namespace hv {

std::string slangRelFile(const slang::SourceManager& sm,
                         const slang::SourceLocation& loc,
                         const std::string& rootDir) {
  const std::string raw(sm.getFileName(loc));
  if (raw.empty()) { return std::string(); }
  if (!slangstage::hasStagedPaths()) { return makeRelative(raw, rootDir); }
  const std::string abs = normalizeAbs(raw);
  std::string orig;
  if (slangstage::lookupStagedPath(abs, orig)) {
    return makeRelative(orig, rootDir);
  }
  return makeRelative(raw, rootDir);
}

}  // namespace hv
#endif
