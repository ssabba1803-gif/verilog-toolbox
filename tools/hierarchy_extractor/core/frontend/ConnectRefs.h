#pragma once
#include <string>
#include <vector>
#ifdef HIER_HAS_SLANG
#include <slang/ast/Expression.h>

namespace hv {

// 포트 연결·assign 식에서 (넷 심볼 계층 경로, 비트 슬라이스) 참조 하나.
struct ConnRef {
  std::string symPath;
  std::string slice;
  int lo = -1;  // 넷 안에서의 비트 위치 (선택 전이면 -1)
  int hi = -1;
};

// 식에서 넷 참조를 뽑는다. 변환식은 벗기고 선택·연결은 쪼갠다.
void collectConnRefs(const slang::ast::Expression& expr,
                     std::vector<ConnRef>& out);

}  // namespace hv
#endif
