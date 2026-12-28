#include "TopLinkConcat.h"
#include <cctype>
#include <string>
#include <vector>

namespace vpe {
namespace topconcat {
namespace {
std::string trimText(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) { ++a; }
  while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) {
    --b;
  }
  return s.substr(a, b - a);
}
}  // namespace

bool looksLikeConcat(const std::string& raw) {
  const std::string t = trimText(raw);
  return t.size() >= 2 && t.front() == '{' && t.back() == '}';
}

bool hasBalancedBraces(const std::string& text) {
  int depth = 0;
  for (char c : text) {
    if (c == '{') { ++depth; }
    if (c == '}') { --depth; }
    if (depth < 0) { return false; }
  }
  return depth == 0;
}

std::vector<std::string> splitItems(const std::string& raw) {
  std::vector<std::string> out;
  const std::string t = trimText(raw);
  if (t.size() < 2) { return out; }
  const std::string inner = t.substr(1, t.size() - 2);
  int depth = 0;
  std::string cur;
  for (char c : inner) {
    if (c == '{' || c == '[' || c == '(') { ++depth; }
    if (c == '}' || c == ']' || c == ')') { --depth; }
    if (c == ',' && depth == 0) {
      out.push_back(trimText(cur));
      cur.clear();
      continue;
    }
    cur.push_back(c);
  }
  if (!trimText(cur).empty()) { out.push_back(trimText(cur)); }
  return out;
}

}  // namespace topconcat
}  // namespace vpe
