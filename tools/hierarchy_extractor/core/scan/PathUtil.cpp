#include "PathUtil.h"
#include <algorithm>
#include <cctype>
#include <sstream>

namespace hv {

std::string slashPath(const std::string& p) {
  std::string out = p;
  std::replace(out.begin(), out.end(), '\\', '/');
  return out;
}

std::string normalizeAbs(const fs::path& p) {
  std::error_code ec;
  fs::path abs = fs::absolute(p, ec);
  if (ec) { return slashPath(p.generic_string()); }
  fs::path canon = fs::weakly_canonical(abs, ec);
  if (ec) { return slashPath(abs.lexically_normal().generic_string()); }
  return slashPath(canon.generic_string());
}

std::string makeRelative(const std::string& absPath,
                         const std::string& rootAbs) {
  std::error_code ec;
  fs::path rel = fs::relative(fs::path(absPath), fs::path(rootAbs), ec);
  if (ec) { return slashPath(absPath); }
  std::string text = slashPath(rel.generic_string());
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

bool isSourceExt(const fs::path& p) {
  std::string e = lowerText(p.extension().string());
  return e == ".v" || e == ".sv";
}

bool isHeaderExt(const fs::path& p) {
  std::string e = lowerText(p.extension().string());
  return e == ".vh" || e == ".svh";
}

bool isFilelistExt(const fs::path& p) {
  return lowerText(p.extension().string()) == ".f";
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
  auto n = fs::file_size(p, ec);
  if (ec) { return 0; }
  return static_cast<uint64_t>(n);
}

}  // namespace hv
