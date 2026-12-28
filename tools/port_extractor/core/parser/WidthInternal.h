#pragma once
#include <map>
#include <string>
#include "../types/RawPort.h"
#include "RangeParser.h"
#include "WidthCalculator.h"

namespace vpe {
namespace widthdetail {
// 범위식 안의 매크로 접두 `는 값 계산 때 떼어 낸다(`BUS_W-1 -> BUS_W-1).
inline std::string stripMacroTick(const std::string& s) {
  std::string out;
  for (char c : s) {
    if (c != '`') { out.push_back(c); }
  }
  return out;
}
WidthResult makeResolved(long long value, const std::string& detail,
                         const std::string& original);
WidthResult unresolvedWidth(const std::string& why,
                            const std::string& expr);
WidthResult invalidWidth(const std::string& why, const std::string& expr);
WidthResult unsupportedWidth(const std::string& why,
                             const std::string& expr);
bool isBuiltinScalar(const std::string& t);
WidthResult scalarOrType(const RawPort& p);
WidthResult interfaceResult(const RawPort& p);
std::string combineOriginal(const RangeParseResult& rr,
                            const RangeParseResult& ar);
WidthResult evalRangeDims(const RangeParseResult& rr,
    const RangeParseResult& ar,
    const std::map<std::string, long long>& vars);
}  // namespace widthdetail
}  // namespace vpe
