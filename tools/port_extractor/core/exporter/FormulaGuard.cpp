#include "FormulaGuard.h"
#include <cctype>

namespace vpe {
namespace {
bool skipBeforeFormula(char ch) {
  const unsigned char u = static_cast<unsigned char>(ch);
  return std::isspace(u) != 0 || u < 0x20 || u == 0x7F;
}
}  // namespace

std::string guardFormula(const std::string& text) {
  size_t i = 0;
  while (i < text.size() && skipBeforeFormula(text[i])) { ++i; }
  if (i >= text.size()) { return text; }
  const char c = text[i];
  const bool risky = c == '=' || c == '+' || c == '-' || c == '@';
  if (!risky) { return text; }
  return text.substr(0, i) + "'" + text.substr(i);
}
}  // namespace vpe
