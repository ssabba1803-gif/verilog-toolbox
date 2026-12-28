#include <map>
#include <optional>
#include <string>
#include "../parser/ExpressionEval.h"
#include "../reader/DefineScanner.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
std::map<std::string, long long> defineInts(
    const std::map<std::string, std::string>& defines) {
  std::map<std::string, long long> out;
  bool changed = true;
  while (changed) {
    changed = false;
    for (const auto& kv : defines) {
      if (out.count(kv.first) != 0) { continue; }
      std::optional<long long> v = literalDefineValue(kv.second);
      if (!v.has_value()) { v = evalExpr(kv.second, out); }
      if (!v.has_value()) { continue; }
      out[kv.first] = *v;
      changed = true;
    }
  }
  return out;
}

std::map<std::string, long long> mergedDefineInts(
    const std::map<std::string, std::string>& cfgDefines,
    const std::map<std::string, std::string>& autoDefines) {
  std::map<std::string, std::string> all = autoDefines;
  for (const auto& kv : cfgDefines) { all[kv.first] = kv.second; }
  return defineInts(all);
}
}  // namespace pipeline
}  // namespace vpe
