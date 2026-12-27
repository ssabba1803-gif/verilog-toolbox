#include "IncludeGraph.h"
#include "PathUtil.h"
#include <cctype>
#include <fstream>

namespace hv {

std::vector<std::string> findIncludeNames(const std::string& fileAbs) {
  std::vector<std::string> out;
  std::ifstream in(pathFromUtf8(fileAbs));
  if (!in) { return out; }
  std::string line;
  while (std::getline(in, line)) {
    size_t pos = 0;
    while ((pos = line.find("`include", pos)) != std::string::npos) {
      size_t i = pos + 8;
      while (i < line.size() &&
             std::isspace(static_cast<unsigned char>(line[i]))) {
        i++;
      }
      if (i >= line.size()) { break; }
      const char q = line[i];
      if (q != '"' && q != '<') { pos = i; continue; }
      const char close = (q == '"') ? '"' : '>';
      const size_t end = line.find(close, i + 1);
      if (end == std::string::npos) { break; }
      out.push_back(line.substr(i + 1, end - i - 1));
      pos = end + 1;
    }
  }
  return out;
}

std::string resolveIncludePath(const std::string& incName,
                               const std::string& fromFileAbs,
                               const std::vector<std::string>& includeDirs) {
  const fs::path name = pathFromUtf8(incName);
  if (name.is_absolute() && fs::exists(name)) { return normalizeAbs(name); }
  const fs::path local = pathFromUtf8(fromFileAbs).parent_path() / name;
  std::error_code ec;
  if (fs::exists(local, ec)) { return normalizeAbs(local); }
  for (const std::string& dir : includeDirs) {
    const fs::path cand = pathFromUtf8(dir) / name;
    if (fs::exists(cand, ec)) { return normalizeAbs(cand); }
  }
  return "";
}

}  // namespace hv
