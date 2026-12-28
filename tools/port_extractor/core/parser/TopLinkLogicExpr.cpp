#include <string>
#include "TopLinkLogicInternal.h"

namespace vpe {
namespace toplogic {
namespace {
std::string trimSpaces(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && s[a] == ' ') { ++a; }
  while (b > a && s[b - 1] == ' ') { --b; }
  return s.substr(a, b - a);
}
}  // namespace

bool underRoot(const std::string& path, const std::string& root) {
  return path.size() > root.size() &&
         path.compare(0, root.size(), root) == 0 &&
         path[root.size()] == '.';
}

bool sameFinding(const Finding& a, const Finding& b) {
  return a.kind == b.kind && a.srcKind == b.srcKind && a.line == b.line &&
         a.file == b.file && a.symPath == b.symPath &&
         a.lo == b.lo && a.hi == b.hi;
}

std::string spacedAssign(const std::string& s) {
  const size_t eq = s.find('=');
  if (eq == std::string::npos) { return s; }
  const bool le = eq > 0 && s[eq - 1] == '<';
  const std::string lhs = trimSpaces(s.substr(0, le ? eq - 1 : eq));
  const std::string rhs = trimSpaces(s.substr(eq + 1));
  return lhs + (le ? " <= " : " = ") + rhs;
}

}  // namespace toplogic
}  // namespace vpe
