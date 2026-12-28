#pragma once
#include <algorithm>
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
#ifdef VPE_CLI_AVAILABLE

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

// 테스트 실행 파일 위치에서 port_extract 실행 파일을 찾는다(멀티·단일
// 구성 빌드 폴더 모두 대비).
inline std::filesystem::path findCli() {
  const std::filesystem::path dir = selfDir();
  if (dir.empty()) { return {}; }
  const char* names[] = {"port_extract.exe", "port_extract"};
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

inline void prependQtPath() {
#ifdef _WIN32
  char* qt = nullptr;
  char* old = nullptr;
  size_t len = 0;
  if (_dupenv_s(&qt, &len, "QT_ROOT_DIR") != 0 || qt == nullptr) {
    return;
  }
  if (_dupenv_s(&old, &len, "PATH") != 0) { old = nullptr; }
  std::string path = std::string(qt) + "/bin";
  if (old != nullptr) { path += ";" + std::string(old); }
  std::free(qt); std::free(old);
  _putenv_s("PATH", path.c_str());
#endif
}

inline int runCli(const std::filesystem::path& exe, const std::string& args) {
  prependQtPath();
  const std::string inner = "\"" + exe.string() + "\" " + args;
#ifdef _WIN32
  // cmd.exe는 앞뒤가 모두 따옴표이면 바깥 따옴표를 벗겨낸다. 한 겹 더 감싼다.
  return std::system(("\"" + inner + "\"").c_str());
#else
  // POSIX system()은 wait 상태(종료 코드 << 8)를 돌려주므로 벗겨 낸다.
  const int st = std::system(inner.c_str());
  if (st == -1) { return -1; }
  if (WIFEXITED(st)) { return WEXITSTATUS(st); }
  return WIFSIGNALED(st) ? 128 + WTERMSIG(st) : st;
#endif
}

inline std::string quoted(const std::filesystem::path& p) {
  return "\"" + p.string() + "\"";
}
#endif
}  // namespace cliutil
