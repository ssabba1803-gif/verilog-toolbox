#pragma once
#ifdef VPE_HAS_SLANG
#include <vector>
#include <slang/ast/expressions/SelectExpressions.h>
#include "TopLinkConnect.h"

namespace vpe {
namespace topdetail {
bool refConstInt(const slang::ast::Expression& e, int& out);
void appendRefs(const std::vector<NetRef>& base, std::vector<NetRef>& out);
void applyBitRange(const std::vector<NetRef>& base, int selLo, int selHi,
                   std::vector<NetRef>& out);
void collectElement(const slang::ast::ElementSelectExpression& e,
                    std::vector<NetRef>& out);
void collectRange(const slang::ast::RangeSelectExpression& e,
                  std::vector<NetRef>& out);
}  // namespace topdetail
}  // namespace vpe
#endif
