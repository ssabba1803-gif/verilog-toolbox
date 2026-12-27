#include "FilelistWriter.h"
#include "PathUtil.h"
#include <set>

namespace hv {

std::string buildUsedFilelist(const HierarchyResult& result) {
  std::set<std::string> dirs;
  for (const std::string& h : result.usedHeaders) {
    const fs::path p(h);
    const std::string dir = p.has_parent_path()
        ? slashPath(p.parent_path().generic_string()) : ".";
    if (dir != ".") { dirs.insert(dir); }
  }
  std::string out;
  for (const std::string& d : dirs) { out += "+incdir+" + d + "\n"; }
  for (const std::string& f : result.usedFiles) { out += f + "\n"; }
  return out;
}

}  // namespace hv
