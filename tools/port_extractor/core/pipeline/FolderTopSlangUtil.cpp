#include "FolderTopSlangUtil.h"
#ifdef VPE_HAS_SLANG
#include <utility>
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace ftop {
using namespace slang;
using namespace slang::ast;

PrepSet::~PrepSet() {
  for (PreparedInputs& p : parts) { cleanupPrepared(p); }
}

void PrepSet::add(const std::string& f, const ExtractConfig& base,
                  const std::string& tempBase) {
  ExtractConfig sc;
  sc.inputFiles = {f};
  sc.allowSvExtension = true;
  sc.defines = base.defines;
  sc.extraIncludeDirs = base.extraIncludeDirs;
  PreparedInputs p = prepareInputs(sc, tempBase);
  if (!p.ok || p.utf8Files.empty()) {
    cleanupPrepared(p);
    return;
  }
  for (const std::string& d : p.includeDirs) { dirs.push_back(d); }
  for (const auto& kv : p.utf8ToOriginal) { origOf[kv.first] = kv.second; }
  utf8.push_back(p.utf8Files[0]);
  parts.push_back(std::move(p));
}

std::string origOfSlang(const PrepSet& set, const SourceManager& sm,
                        SourceLocation loc) {
  const std::string f = std::string(sm.getFileName(loc));
  auto it = set.origOf.find(f);
  if (it != set.origOf.end()) { return it->second; }
  const std::string key = pathKey(f);
  for (const auto& kv : set.origOf) {
    if (pathKey(kv.first) == key) { return kv.second; }
  }
  return f;
}

std::string relPath(const std::string& full, const std::string& root) {
  const std::string prefix = root + ".";
  if (full.size() > prefix.size() &&
      full.compare(0, prefix.size(), prefix) == 0) {
    return full.substr(prefix.size());
  }
  return full;
}

ChildScan::ChildScan(const InstanceSymbol& r)
    : root(r), rootPath(r.getHierarchicalPath()) {}

void ChildScan::handle(const InstanceSymbol& inst) {
  if (&inst == &root) {
    visitDefault(inst);
    return;
  }
  children.push_back(&inst);
}

void ChildScan::handle(const GenerateBlockSymbol& b) { visitDefault(b); }
void ChildScan::handle(const GenerateBlockArraySymbol& a) { visitDefault(a); }
void ChildScan::handle(const InstanceArraySymbol& a) { visitDefault(a); }
}  // namespace ftop
}  // namespace vpe
#endif
