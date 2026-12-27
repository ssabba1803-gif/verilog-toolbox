#include "FilelistParserInternal.h"
#include "PathUtil.h"

namespace hv {
namespace detail {
namespace {

void addUniqueDir(std::vector<std::string>& v, const std::string& s) {
  for (const std::string& x : v) {
    if (x == s) { return; }
  }
  v.push_back(s);
}

}  // namespace

std::string filelistResolveFrom(const fs::path& base, const std::string& p) {
  const fs::path fp = pathFromUtf8(p);
  return fp.is_absolute() ? normalizeAbs(fp) : normalizeAbs(base / fp);
}

void filelistAddDefineText(const std::string& text, FilelistData& out) {
  const size_t eq = text.find('=');
  const std::string name =
      trimText(eq == std::string::npos ? text : text.substr(0, eq));
  if (name.empty()) { return; }
  out.defines[name] = eq == std::string::npos ? "" : text.substr(eq + 1);
}

void filelistAddDefineList(const std::string& rest, FilelistData& out) {
  size_t start = 0;
  while (start <= rest.size()) {
    size_t pos = rest.find('+', start);
    if (pos == std::string::npos) { pos = rest.size(); }
    filelistAddDefineText(rest.substr(start, pos - start), out);
    start = pos + 1;
  }
}

void filelistAddIncdirs(const std::string& rest, const fs::path& base,
                        FilelistData& out) {
  size_t start = 0;
  while (start <= rest.size()) {
    size_t pos = rest.find('+', start);
    if (pos == std::string::npos) { pos = rest.size(); }
    const std::string dir = rest.substr(start, pos - start);
    if (!dir.empty()) {
      addUniqueDir(out.includeDirs, filelistResolveFrom(base, dir));
    }
    start = pos + 1;
  }
}

bool filelistFail(std::string& err, const std::string& msg) {
  err = msg;
  return false;
}

}  // namespace detail
}  // namespace hv
