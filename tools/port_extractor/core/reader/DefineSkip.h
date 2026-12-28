#pragma once
#include <cstddef>
#include <string>

namespace vpe {
namespace defskip {
size_t newlinesIn(const std::string& t, size_t a, size_t b);
void skipString(const std::string& t, size_t& i);
void skipBlockComment(const std::string& t, size_t& i, int& line);
}  // namespace defskip
}  // namespace vpe
