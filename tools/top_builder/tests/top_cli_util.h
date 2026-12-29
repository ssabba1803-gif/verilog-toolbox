#pragma once
#include <cstdlib>
#include <filesystem>
#include <string>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace cliutil {

inline std::filesystem::path selfDir() {
#ifdef _WIN32
  wchar_t buf[4096];
  const DWORD n = GetModuleFileNameW(nullptr, buf, 4096);
  if (n == 0 || n >= 4096u) { return {}; }
  return std::filesystem::path(std::wstring(buf, n)).parent_path();
#else
  char buf[4096];
  const ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf));
  if (n <= 0) { return {}; }
  return std::filesystem::path(std::string(buf, static_cast<size_t>(n)))
      .parent_path();
#endif
}

inline std::filesystem::path findTopCli() {
  const std::filesystem::path dir = selfDir();
  if (dir.empty()) { return {}; }
  const char* names[] = {"top_build.exe", "top_build"};
  const char* subs[] = {"../cli/Release", "../cli", "../cli/Debug",
                        "../../cli/Release", "../../cli"};
  for (const char* sub : subs) {
    for (const char* name : names) {
      const std::filesystem::path p = dir / sub / name;
      std::error_code ec;
      if (std::filesystem::is_regular_file(p, ec)) { return p; }
    }
  }
  return {};
}

inline int runCli(const std::filesystem::path& exe, const std::string& args) {
  const std::string inner = "\"" + exe.string() + "\" " + args;
#ifdef _WIN32
  return std::system(("\"" + inner + "\" > NUL 2>&1").c_str());
#else
  const int st = std::system((inner + " >/dev/null 2>&1").c_str());
  if (st == -1) { return -1; }
  return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
#endif
}

}  // namespace cliutil
