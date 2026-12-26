#pragma once
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <string>

namespace cliutil {
#ifdef VPE_CLI_PATH
inline void prependQtPath() {
#ifdef _WIN32
  const char* qt = std::getenv("QT_ROOT_DIR");
  if (qt == nullptr) { return; }
  const char* old = std::getenv("PATH");
  std::string path = std::string(qt) + "/bin";
  if (old != nullptr) { path += ";" + std::string(old); }
  _putenv_s("PATH", path.c_str());
#endif
}

inline int runCli(const std::string& args) {
  prependQtPath();
  std::string exe = VPE_CLI_PATH;
#ifdef _WIN32
  std::replace(exe.begin(), exe.end(), '/', '\\');
#endif
  const std::string inner = "\"" + exe + "\" " + args;
#ifdef _WIN32
  // cmd.exe는 앞뒤가 모두 따옴표이면 바깥 따옴표를 벗겨낸다. 한 겹 더 감싼다.
  return std::system(("\"" + inner + "\"").c_str());
#else
  return std::system(inner.c_str());
#endif
}

inline std::string quoted(const std::filesystem::path& p) {
  return "\"" + p.string() + "\"";
}
#endif
}  // namespace cliutil
