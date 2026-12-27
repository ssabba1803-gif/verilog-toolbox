#include "FolderSyntaxCheck.h"
#include "../frontend/SlangRunOnce.h"
#include "../report/SyntaxReport.h"
#include "../scan/FolderScanner.h"
#include "../scan/PathUtil.h"
#include <algorithm>
#include <chrono>

namespace hv {
namespace {

void addUndefinedFromDiags(const std::vector<DiagnosticItem>& diags,
                           std::vector<std::string>& out) {
  const std::string key = "unknown module '";
  for (const DiagnosticItem& d : diags) {
    if (d.code != "UnknownModule") { continue; }
    const size_t pos = d.message.find(key);
    if (pos == std::string::npos) { continue; }
    const size_t start = pos + key.size();
    const size_t end = d.message.find('\'', start);
    if (end == std::string::npos) { continue; }
    const std::string name = d.message.substr(start, end - start);
    if (std::find(out.begin(), out.end(), name) == out.end()) {
      out.push_back(name);
    }
  }
  std::sort(out.begin(), out.end());
}

bool hasDiagForFile(const std::vector<DiagnosticItem>& diags,
                    const std::string& rel) {
  for (const DiagnosticItem& d : diags) {
    if (d.file == rel) { return true; }
  }
  return false;
}

}  // namespace

SyntaxReport runFolderSyntaxCheck(const ScanConfig& cfg) {
  const auto t0 = std::chrono::steady_clock::now();
  SyntaxReport rep;
  ScannedFiles scanned;
  std::string err;
  if (!scanInputs(cfg, scanned, err)) {
    rep.fatalError = err;
    rep.text = buildSyntaxReportText(rep);
    return rep;
  }
  rep.rootDir = scanned.rootDir;
  rep.filesChecked = static_cast<int>(scanned.sources.size());
  for (const std::string& s : scanned.sources) {
    rep.checkedFiles.push_back(makeRelative(s, rep.rootDir));
  }
  SlangInput in;
  in.sourceFiles = scanned.sources;
  in.includeDirs = scanned.includeDirs;
  for (const auto& kv : scanned.defines) {
    in.defines.push_back(kv.second.empty()
        ? kv.first : kv.first + "=" + kv.second);
  }
  in.rootDir = rep.rootDir;
  RunOnceResult r = runSlangOnce(in, "", false);
  if (!r.fatalError.empty()) { rep.fatalError = r.fatalError; }
  rep.diagnostics = r.diagnostics;
  for (const DiagnosticItem& d : rep.diagnostics) {
    if (d.severity == "ERROR") { rep.errorCount++; }
    if (d.severity == "WARN") { rep.warningCount++; }
  }
  addUndefinedFromDiags(rep.diagnostics, rep.undefinedModules);
  for (const std::string& f : rep.checkedFiles) {
    if (!hasDiagForFile(rep.diagnostics, f)) { rep.cleanFiles.push_back(f); }
  }
  rep.ok = rep.fatalError.empty();
  const auto t1 = std::chrono::steady_clock::now();
  rep.elapsedMs =
      std::chrono::duration<double, std::milli>(t1 - t0).count();
  rep.text = buildSyntaxReportText(rep);
  return rep;
}

}  // namespace hv
