#include "TopLinkPrepare.h"
#include <filesystem>
#include <string>
#include <vector>
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace {
std::string parentDirOf(const std::string& file) {
  return pathToUtf8(pathFromUtf8(file).parent_path());
}

bool inTempDir(const std::string& dir, const PreparedInputs& prep) {
  return !prep.tempDir.empty() && dir.rfind(prep.tempDir, 0) == 0;
}

void addUnique(std::vector<std::string>& v, const std::string& s) {
  if (s.empty()) { return; }
  const std::string key = pathKey(s);
  for (const std::string& x : v) {
    if (pathKey(x) == key) { return; }
  }
  v.push_back(s);
}

std::string trimClip(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) { ++a; }
  while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' ||
                   s[b - 1] == '\r')) { --b; }
  std::string out = s.substr(a, b - a);
  if (out.size() <= 100) { return out; }
  size_t cut = 100;
  while (cut > 0 && (static_cast<unsigned char>(out[cut]) & 0xC0) == 0x80) {
    --cut;
  }
  out.resize(cut);
  return out + "...";
}
}  // namespace

std::vector<std::string> topExtraDirs(const ExtractConfig& cfg,
                                      const PreparedInputs& prep) {
  std::vector<std::string> dirs;
  for (const std::string& d : cfg.extraIncludeDirs) { addUnique(dirs, d); }
  if (!cfg.inputFiles.empty()) {
    addUnique(dirs, parentDirOf(cfg.inputFiles[0]));
  }
  for (const std::string& d : prep.includeDirs) {
    if (inTempDir(d, prep)) { continue; }
    addUnique(dirs, d);
  }
  return dirs;
}

void fillSnippet(Diagnostic& d, const std::string& text) {
  if (d.line <= 0 || text.empty() || !d.snippet.empty()) { return; }
  int cur = 1;
  size_t start = 0;
  for (size_t i = 0; i <= text.size(); ++i) {
    if (i < text.size() && text[i] != '\n') { continue; }
    if (cur == d.line) {
      d.snippet = trimClip(text.substr(start, i - start));
      return;
    }
    ++cur;
    start = i + 1;
  }
}

void copyPrepWarnings(const PreparedInputs& topPrep, TopAnalysis& out) {
  const std::string topPath =
      topPrep.sources.empty() ? "" : topPrep.sources[0].path;
  for (Diagnostic d : topPrep.diagnostics) {
    d.severity = Severity::Warning;
    d.stage = "Top 연동";
    const bool onTop = !topPath.empty() && !d.file.empty() &&
                       pathKey(d.file) == pathKey(topPath);
    if (onTop) { fillSnippet(d, topPrep.sources[0].text); }
    out.diagnostics.push_back(d);
  }
}
}  // namespace vpe
