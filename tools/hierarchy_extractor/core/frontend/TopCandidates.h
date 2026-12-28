#pragma once
#include <string>
#include <vector>
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/CompilationUnitSymbols.h>
#include <slang/ast/symbols/InstanceSymbols.h>

namespace hv {

// 최상위 인스턴스를 하위(서브트리) 인스턴스 수 내림차순 → 이름 오름차순으로
// 정렬해 names와 같은 순서의 counts에 넣는다.
void collectTopCandidates(const slang::ast::RootSymbol& root,
                          std::vector<std::string>& names,
                          std::vector<int>& counts);

}  // namespace hv
#endif
