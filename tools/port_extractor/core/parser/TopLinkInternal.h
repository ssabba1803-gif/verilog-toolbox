#pragma once
#include <string>
#include "../types/TopLinkTypes.h"
#include "TopLinkConcat.h"

#ifdef VPE_HAS_SLANG
#include <slang/ast/Expression.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/text/SourceManager.h>

namespace vpe {
namespace topdetail {
// Conversion/Assignment 래퍼를 벗긴 실제 연결 식.
const slang::ast::Expression& unwrapConn(
    const slang::ast::Expression& e);
// 연결 식 원문을 공백 정리해 돌려준다(문법 노드가 없으면 빈 문자열).
std::string connText(const slang::ast::Expression& e);
// 연결 식에서 Top Type(input/output/inout/wire/const/"")을 판별한다.
std::string topTypeOf(const slang::ast::Expression& e);
// 식이 가리키는 심볼의 Top 쪽 유형을 판별한다.
std::string topTypeForSymbol(const slang::ast::Symbol* sym);
// 인스턴스 하나의 모든 포트 연결을 채운다.
TopInstanceLink collectInstance(const slang::ast::InstanceSymbol& inst,
                                const std::string& rootPath,
                                const slang::SourceManager& sm);
}  // namespace topdetail
}  // namespace vpe
#endif
