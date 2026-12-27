#include "PathUtil.h"
#include <algorithm>
#include <cctype>
#include <sstream>

namespace hv {

std::string makeRelative(const std::string& absPath,
                         const std::string& rootAbs) {
  std::error_code ec;
  fs::path rel = fs::relative(pathFromUtf8(absPath), pathFromUtf8(rootAbs),
                              ec);
  if (ec) { return slashPath(absPath); }
  std::string text = pathToUtf8(rel);
  if (text.rfind("../", 0) == 0 || text == "..") {
    return slashPath(absPath);
  }
  return text;
}

std::string lowerText(const std::string& s) {
  std::string out = s;
  std::transform(out.begin(), out.end(), out.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return out;
}

bool isSourceExt(const std::string& utf8Path) {
  const std::string e = lowerText(pathToUtf8(pathFromUtf8(utf8Path)
                                                 .extension()));
  return e == ".v" || e == ".sv";
}

bool isHeaderExt(const std::string& utf8Path) {
  const std::string e = lowerText(pathToUtf8(pathFromUtf8(utf8Path)
                                                 .extension()));
  return e == ".vh" || e == ".svh";
}

bool isFilelistExt(const std::string& utf8Path) {
  return lowerText(pathToUtf8(pathFromUtf8(utf8Path).extension())) == ".f";
}

std::string trimText(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) { a++; }
  while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) {
    b--;
  }
  return s.substr(a, b - a);
}

std::string joinCsv(const std::vector<std::string>& items) {
  std::string out;
  for (size_t i = 0; i < items.size(); i++) {
    if (i > 0) { out += ", "; }
    out += items[i];
  }
  return out;
}

uint64_t fileSizeBytes(const std::string& p) {
  std::error_code ec;
  auto n = fs::file_size(pathFromUtf8(p), ec);
  if (ec) { return 0; }
  return static_cast<uint64_t>(n);
}

}  // namespace hv
