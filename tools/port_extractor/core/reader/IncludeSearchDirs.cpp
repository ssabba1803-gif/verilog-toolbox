#include "IncludeSearch.h"
#include <filesystem>
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace {
const char* const kSubDirs[] = {
    "include", "inc", "hdr", "hdrs", "header", "headers",
    "rtl", "common", "src", "pkg"};

std::string absDirOf(const std::string& file) {
  std::error_code ec;
  const std::filesystem::path abs =
      std::filesystem::absolute(pathFromUtf8(file), ec);
  return pathToUtf8(abs.parent_path());
}

bool isDir(const std::string& dir) {
  std::error_code ec;
  return std::filesystem::is_directory(pathFromUtf8(dir), ec);
}

void addUnique(std::vector<std::string>& dirs, const std::string& dir) {
  if (dir.empty() || !isDir(dir)) { return; }
  const std::string key = pathKey(dir);
  for (const std::string& d : dirs) {
    if (pathKey(d) == key) { return; }
  }
  dirs.push_back(dir);
}
}  // namespace

std::vector<std::string> buildIncludeDirs(const std::string& primaryPath,
    const std::vector<std::string>& extraDirs) {
  std::vector<std::string> dirs;
  std::string cur = absDirOf(primaryPath);
  for (int level = 0; level < 3 && !cur.empty(); ++level) {
    addUnique(dirs, cur);
    for (const char* sub : kSubDirs) {
      addUnique(dirs, cur + "/" + sub);
    }
    const std::filesystem::path up =
        pathFromUtf8(cur).parent_path();
    const std::string upUtf8 = pathToUtf8(up);
    if (upUtf8 == cur || upUtf8.empty()) { break; }
    cur = upUtf8;
  }
  for (const std::string& d : extraDirs) {
    if (d.empty()) { continue; }
    addUnique(dirs, pathToUtf8(std::filesystem::absolute(pathFromUtf8(d))));
  }
  return dirs;
}
}  // namespace vpe
