#pragma once
#include <optional>
#include <string>
#include <vector>

namespace vpe {
struct DefineRef {
  std::string name;
  std::string value;
  int line = 0;
};

// `define NAME 값 을 주석·문자열을 건너뛰며 모은다(값은 줄 끝까지).
std::vector<DefineRef> scanDefines(const std::string& text);
// 32, 8'hFF, 'd10 같은 정수 리터럴을 숫자로 바꾼다. 식이면 nullopt.
std::optional<long long> literalDefineValue(const std::string& value);
}  // namespace vpe
