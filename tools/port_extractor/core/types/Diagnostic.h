#pragma once
#include <string>
#include "Severity.h"

namespace vpe {
struct Diagnostic {
  Severity severity = Severity::Info;
  std::string code;
  std::string stage;
  std::string file;
  int line = 0;
  int column = 0;
  std::string message;
  std::string fixHint;
  std::string snippet;  // 문제가 난 코드 줄 원문(앞뒤 공백 제거)
};
}  // namespace vpe
