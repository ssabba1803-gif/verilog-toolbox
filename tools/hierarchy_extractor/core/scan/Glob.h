#pragma once
#include <string>
#include <vector>

namespace hv {

// Glob with '*' (any chars, including '/') and '?' (one char).
bool globMatch(const std::string& pat, const std::string& text);
bool isExcluded(const std::string& relPath,
                const std::vector<std::string>& patterns);

}  // namespace hv
