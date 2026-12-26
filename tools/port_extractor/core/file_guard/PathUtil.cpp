#include "PathUtil.h"
#include <filesystem>

namespace vpe {
std::filesystem::path pathFromUtf8(const std::string& utf8) {
  std::u8string u8(utf8.begin(), utf8.end());
  return std::filesystem::path(u8);
}

std::string pathToUtf8(const std::filesystem::path& p) {
  std::u8string u8 = p.generic_u8string();
  return std::string(u8.begin(), u8.end());
}

namespace {
std::string lowerAscii(std::string s) {
#ifdef _WIN32
  for (char& c : s) {
    if (c >= 'A' && c <= 'Z') { c = static_cast<char>(c + 32); }
  }
#endif
  return s;
}
}  // namespace

std::string pathKey(const std::string& utf8) {
  std::error_code ec;
  std::filesystem::path p = std::filesystem::weakly_canonical(
      pathFromUtf8(utf8), ec);
  if (ec) { p = std::filesystem::absolute(pathFromUtf8(utf8), ec); }
  if (ec) { return lowerAscii(utf8); }
  return lowerAscii(pathToUtf8(p));
}
}  // namespace vpe
