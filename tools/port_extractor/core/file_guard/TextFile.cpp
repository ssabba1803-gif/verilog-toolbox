#include "TextFile.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <system_error>
#include "FileGuard.h"
#include "PathUtil.h"

namespace vpe {
namespace {
std::string tempSibling(const std::filesystem::path& p) {
  static std::atomic<unsigned> counter{0};
  const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::steady_clock::now().time_since_epoch()).count();
  std::filesystem::path t = p;
  t += ".tmp_" + std::to_string(ms) + "_" +
       std::to_string(counter.fetch_add(1));
  return pathToUtf8(t);
}
}  // namespace

ReadResult readFileCapped(const std::string& path, std::size_t limit,
                          std::string& out) {
  out.clear();
  std::ifstream in(pathFromUtf8(path), std::ios::binary);
  if (!in) { return ReadResult::OpenFailed; }
  char buf[64 * 1024];
  while (out.size() <= limit) {
    const std::size_t want =
        (std::min)(sizeof(buf), limit + 1 - out.size());
    in.read(buf, static_cast<std::streamsize>(want));
    const std::streamsize got = in.gcount();
    if (got <= 0) { break; }
    out.append(buf, static_cast<std::size_t>(got));
  }
  if (out.size() > limit) {
    out.clear();
    return ReadResult::TooLarge;
  }
  if (in.bad()) {
    out.clear();
    return ReadResult::ReadFailed;
  }
  return ReadResult::Ok;
}

bool readAllBytes(const std::string& path, std::string& out) {
  return readFileCapped(path, kMaxSourceBytes, out) == ReadResult::Ok;
}

bool writeAllBytes(const std::string& path, const std::string& data) {
  std::error_code ec;
  std::filesystem::path p = pathFromUtf8(path);
  if (p.has_parent_path()) {
    std::filesystem::create_directories(p.parent_path(), ec);
  }
  // 같은 폴더의 임시 파일에 끝까지 쓰고 닫은 뒤에만 대상으로 교체한다.
  const std::string tmpPath = tempSibling(p);
  {
    std::ofstream out(pathFromUtf8(tmpPath),
                      std::ios::binary | std::ios::trunc);
    if (!out) { return false; }
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    out.flush();
    if (!out.good()) {
      out.close();
      std::filesystem::remove(pathFromUtf8(tmpPath), ec);
      return false;
    }
    out.close();
    if (out.fail()) {
      std::filesystem::remove(pathFromUtf8(tmpPath), ec);
      return false;
    }
  }
  // 같은 폴더(같은 볼륨) 안에서 대상 파일을 지우지 않고 교체한다.
  // moveReplace가 교체 직전에 임시 파일을 디스크까지 내린다(fsync/FlushFileBuffers).
  // 교체가 실패하면 기존 대상 파일은 그대로 남고 임시 파일만 지운다.
  std::string moveErr;
  if (!moveReplace(tmpPath, path, moveErr)) {
    std::filesystem::remove(pathFromUtf8(tmpPath), ec);
    return false;
  }
  return true;
}
}  // namespace vpe
