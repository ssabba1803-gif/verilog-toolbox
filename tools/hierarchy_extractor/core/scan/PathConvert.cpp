#include "PathUtil.h"
#include <algorithm>

namespace hv {

fs::path pathFromUtf8(const std::string& utf8) {
  const std::u8string u8(utf8.begin(), utf8.end());
  return fs::path(u8);
}

std::string pathToUtf8(const fs::path& p) {
  const std::u8string u8 = p.generic_u8string();
  return std::string(u8.begin(), u8.end());
}

std::string slashPath(const std::string& p) {
  std::string out = p;
  std::replace(out.begin(), out.end(), '\\', '/');
  return out;
}

std::string normalizeAbs(const fs::path& p) {
  std::error_code ec;
  fs::path abs = fs::absolute(p, ec);
  if (ec) { return pathToUtf8(p); }
  fs::path canon = fs::weakly_canonical(abs, ec);
  if (ec) { return pathToUtf8(abs.lexically_normal()); }
  return pathToUtf8(canon);
}

std::string normalizeAbs(const std::string& utf8Path) {
  return normalizeAbs(pathFromUtf8(utf8Path));
}

}  // namespace hv
