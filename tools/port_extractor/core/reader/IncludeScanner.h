#pragma once
#include <string>
#include <vector>

namespace vpe {
struct IncludeRef {
  std::string name;
  std::string fromFile;
  int line = 0;
  int column = 0;
};

// 주석·문자열을 건너뛰며 `include "..." / `include <...> 지시문을 찾는다.
std::vector<IncludeRef> scanIncludes(const std::string& text);
}  // namespace vpe
