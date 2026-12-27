#pragma once
#include "../types/ConnectTypes.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/InstanceSymbols.h>

namespace hv {

// 선택한 Top 아래 전체 인스턴스의 포트 연결·넷·assign 별칭을 수집한다.
void collectConnections(const slang::ast::InstanceSymbol& top,
                        const slang::SourceManager& sm,
                        const std::string& rootDir, ConnectGraph& out);

}  // namespace hv
#endif
