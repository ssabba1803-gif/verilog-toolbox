#pragma once
#include <map>
#include <string>
#include <vector>

namespace hv {

struct FilelistData {
  std::vector<std::string> files;        // absolute normalized paths
  std::vector<std::string> includeDirs;  // absolute normalized dirs
  std::map<std::string, std::string> defines;
};

bool parseFilelist(const std::string& path, FilelistData& out,
                   std::string& err);

}  // namespace hv
