#pragma once
#include "parser/ConstantRules.h"

namespace bypass {
namespace cdetail {

inline bool fitsSize(unsigned long long v, int size) {
  if (size >= 64) { return true; }
  return v < (1ULL << size);
}

ConstValue bad(const QString& cause, const QString& action);
ConstValue tooBig(const QString& text);
ConstValue parseDecimal(const QString& t);
ConstValue parseCStyle(const QString& t);
ConstValue parseVerilogLiteral(const QString& t);

}  // namespace cdetail
}  // namespace bypass
