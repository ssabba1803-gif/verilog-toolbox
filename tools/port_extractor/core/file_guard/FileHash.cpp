#include "FileHash.h"
#include <cstdio>

namespace vpe {
std::string hashBytes(const std::string& data) {
  unsigned long long h = 1469598103934665603ULL;
  for (unsigned char c : data) {
    h ^= static_cast<unsigned long long>(c);
    h *= 1099511628211ULL;
  }
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%016llx", h);
  return std::string(buf);
}
}  // namespace vpe
