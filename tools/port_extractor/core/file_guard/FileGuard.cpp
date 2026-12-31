#include "FileGuard.h"
#include <filesystem>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#endif

namespace vpe {
namespace {
std::filesystem::path toPath(const std::string& s) {
  return std::filesystem::path(std::u8string(s.begin(), s.end()));
}
#ifndef _WIN32
// rename/link 뒤 디렉터리 항목 변경을 디스크에 내린다. 파일 이동 자체는 이미
// 성공했으므로, 디렉터리 fsync를 지원하지 않는 파일시스템(EINVAL 등)이나
// 권한 문제로 실패해도 이동 결과를 실패로 돌리지 않는다(최선 노력).
void syncParentDir(const std::filesystem::path& p) {
  const std::filesystem::path parent = p.parent_path();
  if (parent.empty()) { return; }
  const int fd = ::open(parent.c_str(), O_RDONLY | O_DIRECTORY);
  if (fd < 0) { return; }
  ::fsync(fd);
  ::close(fd);
}
#endif
}  // namespace

bool flushFileToDisk(const std::string& path, std::string& error) {
  const std::filesystem::path p = toPath(path);
#ifdef _WIN32
  HANDLE h = CreateFileW(p.c_str(), GENERIC_WRITE,
                         FILE_SHARE_READ | FILE_SHARE_WRITE |
                             FILE_SHARE_DELETE,
                         nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                         nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    error = "임시 파일을 디스크에 내리려고 열지 못했습니다(Win 오류 " +
            std::to_string(GetLastError()) + "): " + path;
    return false;
  }
  const BOOL flushed = FlushFileBuffers(h);
  const DWORD code = flushed ? 0 : GetLastError();
  CloseHandle(h);
  if (!flushed) {
    error = "디스크 flush 실패(Win 오류 " + std::to_string(code) +
            "): " + path;
    return false;
  }
#else
  const int fd = ::open(p.c_str(), O_RDWR);
  if (fd < 0) {
    error = "임시 파일을 디스크에 내리려고 열지 못했습니다(" +
            std::string(std::strerror(errno)) + "): " + path;
    return false;
  }
  const int rc = ::fsync(fd);
  const int code = errno;
  ::close(fd);
  if (rc != 0) {
    error = "디스크 flush 실패(" + std::string(std::strerror(code)) +
            "): " + path;
    return false;
  }
#endif
  return true;
}

bool moveReplace(const std::string& src, const std::string& dst,
                 std::string& error) {
  // 교체 전에 임시 파일 내용을 디스크까지 내려 전원 차단 때 0바이트·옛
  // 내용이 되지 않게 한다.
  if (!flushFileToDisk(src, error)) { return false; }
#ifdef _WIN32
  // COPY_ALLOWED를 쓰지 않아 다른 볼륨으로의 복사·삭제식 이동을 막는다.
  if (MoveFileExW(toPath(src).c_str(), toPath(dst).c_str(),
                  MOVEFILE_REPLACE_EXISTING)) {
    return true;
  }
  error = "파일 이동 실패: " + dst;
  return false;
#else
  std::error_code ec;
  std::filesystem::rename(toPath(src), toPath(dst), ec);
  if (ec) {
    error = "파일 이동 실패: " + dst + " (" + ec.message() + ")";
    return false;
  }
  syncParentDir(toPath(dst));
  syncParentDir(toPath(src));
  return true;
#endif
}

bool moveExclusive(const std::string& src, const std::string& dst,
                   std::string& error) {
#ifdef _WIN32
  // COPY_ALLOWED 없이 같은 볼륨 안에서만 이동한다(대상이 있으면 실패).
  if (MoveFileExW(toPath(src).c_str(), toPath(dst).c_str(), 0)) {
    return true;
  }
  error = "파일 이동 실패(대상 존재 또는 잠김): " + dst;
  return false;
#else
  if (::link(toPath(src).c_str(), toPath(dst).c_str()) != 0) {
    error = "파일 이동 실패(대상 존재 또는 잠김): " + dst;
    return false;
  }
  std::error_code ec;
  std::filesystem::remove(toPath(src), ec);
  if (ec) {
    std::filesystem::remove(toPath(dst));
    error = "임시 파일 정리 실패: " + src + " (" + ec.message() + ")";
    return false;
  }
  syncParentDir(toPath(dst));
  syncParentDir(toPath(src));
  return true;
#endif
}

bool fileExists(const std::string& path) {
  std::error_code ec;
  return std::filesystem::exists(toPath(path), ec);
}

bool removeFile(const std::string& path) {
  std::error_code ec;
  return std::filesystem::remove(toPath(path), ec);
}
}  // namespace vpe
