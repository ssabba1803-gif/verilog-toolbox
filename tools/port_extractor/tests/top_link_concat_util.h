#pragma once
#include <string>
#include "top_link_util.h"

namespace tlconcat {
inline bool hasConcatDiag(const vpe::ExtractResult& r,
                          const std::string& needle) {
  for (const vpe::Diagnostic& d : r.diagnostics) {
    if (d.code == "vpe-top-concat" &&
        d.message.find(needle) != std::string::npos) {
      return true;
    }
  }
  return false;
}
}  // namespace tlconcat
