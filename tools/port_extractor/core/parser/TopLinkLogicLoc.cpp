#include <string>
#include "TopLinkLogicInternal.h"
#include "TopLinkSlangInternal.h"
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace toplogic {
namespace {
std::string baseName(const std::string& path) {
  const size_t p = path.find_last_of("/\\");
  return p == std::string::npos ? path : path.substr(p + 1);
}
}  // namespace

Loc locOf(const slang::SourceManager& sm, const TopSlangRequest& req,
          slang::SourceLocation loc, int endLine) {
  Loc out;
  const std::string slangFile(sm.getFileName(loc));
  out.file = topslang::mapFile(req, slangFile);
  out.base = baseName(out.file);
  out.topFile = !req.topOrigFiles.empty() &&
      pathKey(out.file) == pathKey(req.topOrigFiles[0]);
  out.line = static_cast<int>(sm.getLineNumber(loc));
  out.endLine = endLine > out.line ? endLine : out.line;
  return out;
}

std::string relName(const std::string& symPath, const std::string& root) {
  const std::string prefix = root + ".";
  if (symPath.size() > prefix.size() &&
      symPath.compare(0, prefix.size(), prefix) == 0) {
    return symPath.substr(prefix.size());
  }
  return symPath;
}

std::string bitsText(int lo, int hi) {
  if (lo < 0) { return ""; }
  const int a = lo <= hi ? lo : hi;
  const int b = lo <= hi ? hi : lo;
  if (a == b) { return "[" + std::to_string(a) + "]"; }
  return "[" + std::to_string(b) + ":" + std::to_string(a) + "]";
}

std::string lineTextAt(const slang::SourceManager& sm,
                       slang::SourceLocation loc) {
  if (!loc.valid()) { return ""; }
  const std::string text(sm.getSourceText(loc.buffer()));
  const size_t line = sm.getLineNumber(loc);
  size_t cur = 1;
  size_t start = 0;
  for (size_t i = 0; i <= text.size(); ++i) {
    if (i < text.size() && text[i] != '\n') { continue; }
    if (cur == line) { return text.substr(start, i - start); }
    ++cur;
    start = i + 1;
  }
  return "";
}

}  // namespace toplogic
}  // namespace vpe
