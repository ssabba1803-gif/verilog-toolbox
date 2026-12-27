#include "FilelistWriter.h"
#include "PathUtil.h"
#include <set>

namespace hv {

std::string buildUsedFilelist(const HierarchyResult& result) {
  std::set<std::string> dirs;
  for (const std::string& h : result.usedHeaders) {
    const fs::path p = pathFromUtf8(h);
    const std::string dir = p.has_parent_path()
        ? pathToUtf8(p.parent_path()) : ".";
    if (dir != ".") { dirs.insert(dir); }
  }
  std::string out;
  for (const std::string& d : dirs) { out += "+incdir+" + d + "\n"; }
  for (const std::string& f : result.usedFiles) { out += f + "\n"; }
  return out;
}

}  // namespace hv
