#pragma once
#include <vector>
#include "ConnectRefs.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/expressions/SelectExpressions.h>

namespace hv {

bool refConstInt(const slang::ast::Expression& e, int& out);
// base(값 전체 또는 부분 선택)에 selLo..selHi 비트 위치를 적용한다.
void applyBitRange(const std::vector<ConnRef>& base, int selLo, int selHi,
                   std::vector<ConnRef>& out);
void appendRefs(const std::vector<ConnRef>& base, std::vector<ConnRef>& out);
void collectElement(const slang::ast::ElementSelectExpression& e,
                    std::vector<ConnRef>& out);
void collectRange(const slang::ast::RangeSelectExpression& e,
                  std::vector<ConnRef>& out);

}  // namespace hv
#endif
