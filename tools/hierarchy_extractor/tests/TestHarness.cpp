#include "TestHarness.h"
#include "scan/PathUtil.h"

namespace hvtest {

std::string caseDir(const std::string& name) {
  return hv::normalizeAbs(std::string(HIER_CASES_DIR) + "/" + name);
}

hv::ScanConfig folderConfig(const std::string& name,
                            const std::string& top) {
  hv::ScanConfig cfg;
  cfg.inputs = {caseDir(name)};
  cfg.topModule = top;
  return cfg;
}

const hv::HierarchyNode* findNode(const hv::HierarchyResult& r,
                                  const std::string& path) {
  for (const auto& n : r.nodes) {
    if (n.fullPath == path) { return &n; }
  }
  return nullptr;
}

bool hasNode(const hv::HierarchyResult& r, const std::string& path) {
  return findNode(r, path) != nullptr;
}

bool hasItem(const std::vector<std::string>& v, const std::string& s) {
  for (const auto& x : v) {
    if (x == s) { return true; }
  }
  return false;
}

bool hasDiag(const hv::HierarchyResult& r, const std::string& file,
             int line) {
  for (const auto& d : r.diagnostics) {
    if (d.file == file && d.line == line) { return true; }
  }
  return false;
}

bool hasUnconnected(const hv::HierarchyResult& r, const std::string& path,
                    const std::string& reason) {
  for (const auto& f : r.unconnected) {
    if (f.path == path && f.reason == reason) { return true; }
  }
  return false;
}

int countSeverity(const std::vector<hv::DiagnosticItem>& d,
                  const std::string& sev) {
  int n = 0;
  for (const auto& x : d) {
    if (x.severity == sev) { n++; }
  }
  return n;
}

}  // namespace hvtest
