#ifdef VPE_HAS_SLANG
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

std::string aliasSuffix(const std::string& alias) {
  return alias.empty() ? std::string() : ", " + alias;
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

std::string locText(const Finding& f) {
  const std::string l = "L" + std::to_string(f.line);
  if (f.topFile) { return l; }
  return f.fileBase + ":" + std::to_string(f.line);
}

std::string locRangeText(const Finding& f) {
  if (f.endLine <= f.line) { return locText(f); }
  if (f.topFile) {
    return "L" + std::to_string(f.line) + "~L" +
           std::to_string(f.endLine);
  }
  return f.fileBase + ":" + std::to_string(f.line) + "~" +
         std::to_string(f.endLine);
}

std::string logicTag(const Finding& f) {
  if (f.kind == "assign") { return "Top assign"; }
  if (f.kind == "ff") { return "Top FF"; }
  if (f.kind == "comb") { return "Top comb"; }
  return "Top 로직 입력";
}

std::string driverNote(const Finding& f, const std::string& alias) {
  std::string out = "점검해 보세요: ";
  if (f.kind == "assign") {
    out += "assign " + locRangeText(f) + " (" + f.exprText +
           aliasSuffix(alias) + ")";
    return out;
  }
  out += f.headText + " " + locRangeText(f);
  if (alias.empty()) { return out; }
  return out + " (" + alias + ")";
}

std::string readOnlyNote(const Finding& f) {
  std::string kind = "always_comb";
  if (f.srcKind == "assign") { kind = "assign"; }
  if (f.srcKind == "ff") { kind = "always"; }
  return "점검해 보세요: " + kind + " " + locRangeText(f) +
         "에서 읽기만 함";
}

TopCheckInfo checkInfoOf(const Finding& f) {
  TopCheckInfo c;
  c.kind = f.kind;
  c.srcKind = f.srcKind;
  c.file = f.file;
  c.fileBase = f.fileBase;
  c.topFile = f.topFile;
  c.line = f.line;
  c.endLine = f.endLine;
  c.expr = f.exprText;
  return c;
}

}  // namespace toplogic
}  // namespace vpe
#endif  // VPE_HAS_SLANG
