#include "IncludeSearch.h"
#include <filesystem>
#include <set>
#include "../file_guard/PathUtil.h"
#include "SourceReader.h"

namespace vpe {
namespace {
bool fileExists(const std::string& path) {
  std::error_code ec;
  return std::filesystem::is_regular_file(pathFromUtf8(path), ec);
}

std::string parentDir(const std::string& file) {
  return pathToUtf8(pathFromUtf8(file).parent_path());
}

std::string findHeader(const std::string& name, const std::string& firstDir,
                       const std::vector<std::string>& dirs) {
  const std::string rel = normalizeIncludeName(name);
  if (!firstDir.empty() && fileExists(firstDir + "/" + rel)) {
    return firstDir + "/" + rel;
  }
  for (const std::string& d : dirs) {
    const std::string cand = d + "/" + rel;
    if (fileExists(cand)) { return cand; }
  }
  return "";
}

void addDirUnique(std::vector<std::string>& dirs, const std::string& d) {
  if (d.empty()) { return; }
  const std::string key = pathKey(d);
  for (const std::string& x : dirs) {
    if (pathKey(x) == key) { return; }
  }
  dirs.push_back(d);
}
}  // namespace

IncludeResolution resolveIncludes(const std::string& primaryPath,
    const std::string& primaryText,
    const std::vector<std::string>& extraDirs) {
  IncludeResolution res;
  res.dirs = buildIncludeDirs(primaryPath, extraDirs);
  struct Job { std::string text; std::string file; };
  std::vector<Job> queue;
  queue.push_back({primaryText, primaryPath});
  std::set<std::string> seen;
  seen.insert(pathKey(primaryPath));
  for (size_t qi = 0; qi < queue.size(); ++qi) {
    const Job job = queue[qi];
    const std::string first = parentDir(job.file);
    for (IncludeRef ref : scanIncludes(job.text)) {
      ref.fromFile = job.file;
      const std::string found = findHeader(ref.name, first, res.dirs);
      if (found.empty()) { res.missing.push_back(ref); continue; }
      const std::string key = pathKey(found);
      if (!seen.insert(key).second) { continue; }
      SourceText st = readSourceText(found);
      if (!st.ok) { res.missing.push_back(ref); continue; }
      res.headerFiles.push_back(found);
      res.headerTexts[found] = st.text;
      addDirUnique(res.dirs, parentDir(found));
      queue.push_back({st.text, found});
    }
  }
  return res;
}
}  // namespace vpe
