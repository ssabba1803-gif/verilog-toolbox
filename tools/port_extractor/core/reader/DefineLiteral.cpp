#include "DefineScanner.h"
#include <cctype>
#include <cstdlib>

namespace vpe {
namespace {
std::string trimValue(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) { ++a; }
  while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) { --b; }
  return s.substr(a, b - a);
}

int literalBase(char b) {
  const char c = static_cast<char>(std::tolower(static_cast<unsigned char>(b)));
  if (c == 'b') { return 2; }
  if (c == 'o') { return 8; }
  if (c == 'h') { return 16; }
  return 10;
}
}  // namespace

std::optional<long long> literalDefineValue(const std::string& value) {
  const std::string s = trimValue(value);
  if (s.empty()) { return std::nullopt; }
  size_t numBegin = 0;
  int base = 10;
  const size_t q = s.find('\'');
  const size_t bs = q == std::string::npos
      ? std::string::npos : s.find_first_of("bBoOdDhH", q + 1);
  if (q != std::string::npos && bs == std::string::npos) {
    return std::nullopt;
  }
  if (bs != std::string::npos) {
    base = literalBase(s[bs]);
    numBegin = bs + 1;
  }
  if (numBegin >= s.size()) { return std::nullopt; }
  std::string digits;
  for (size_t k = numBegin; k < s.size(); ++k) {
    if (s[k] == '_') { continue; }
    digits.push_back(s[k]);
  }
  if (digits.empty()) { return std::nullopt; }
  char* end = nullptr;
  const long long v = std::strtoll(digits.c_str(), &end, base);
  if (end == nullptr || *end != '\0') { return std::nullopt; }
  return v;
}
}  // namespace vpe
