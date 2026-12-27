#include "PathUtil.h"
#include <chrono>
#include <ctime>

namespace hv {
namespace {

std::time_t toTimeT(fs::file_time_type ftime) {
  using namespace std::chrono;
  const auto sys = time_point_cast<system_clock::duration>(
      ftime - fs::file_time_type::clock::now() + system_clock::now());
  return system_clock::to_time_t(sys);
}

void fillLocal(std::tm& tm, std::time_t t) {
#ifdef _WIN32
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
}

}  // namespace

std::string fileMtimeText(const std::string& p) {
  std::error_code ec;
  auto ft = fs::last_write_time(pathFromUtf8(p), ec);
  if (ec) { return ""; }
  std::tm tm{};
  fillLocal(tm, toTimeT(ft));
  char buf[32];
  if (std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm) == 0) {
    return "";
  }
  return std::string(buf);
}

}  // namespace hv
