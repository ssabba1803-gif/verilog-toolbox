#include "PathUtil.h"
#include <chrono>
#include <ctime>

namespace hv {

std::string fileMtimeText(const std::string& p) {
  std::error_code ec;
  auto ft = fs::last_write_time(p, ec);
  if (ec) { return ""; }
  auto sys = std::chrono::clock_cast<std::chrono::system_clock>(ft);
  auto t = std::chrono::system_clock::to_time_t(sys);
  std::tm tm{};
  localtime_r(&t, &tm);
  char buf[32];
  if (std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm) == 0) {
    return "";
  }
  return std::string(buf);
}

}  // namespace hv
