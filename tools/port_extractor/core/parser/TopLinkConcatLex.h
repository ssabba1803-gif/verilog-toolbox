#pragma once
#include <string>
#include "TopLinkConcat.h"

namespace vpe {
namespace topconcat {
namespace lex {
bool allDigits(const std::string& s);
bool isIdent(const std::string& s);
// "[15:8]" · "[3]"을 hi/lo(MSB≥LSB)와 폭으로 읽는다.
bool sliceWidth(const std::string& text, std::string& bits, int& width);
// 13'd0 같은 폭 있는 정수 리터럴이면 폭을 돌려준다.
bool sizedLiteral(const std::string& s, int& width);
}  // namespace lex
}  // namespace topconcat
}  // namespace vpe
