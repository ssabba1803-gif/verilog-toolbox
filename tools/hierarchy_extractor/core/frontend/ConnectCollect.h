#pragma once
#include "../types/ConnectTypes.h"
#include "../types/ProgressTypes.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/InstanceSymbols.h>

namespace hv {

// 선택한 Top 아래 전체 인스턴스의 포트 연결·넷·assign 별칭을 수집한다.
// isCancelled가 참이면 중간에 멈추고 wasCancelled를 true로 남긴다.
void collectConnections(const slang::ast::InstanceSymbol& top,
                        const slang::SourceManager& sm,
                        const std::string& rootDir, ConnectGraph& out,
                        const CancelCallback* isCancelled = nullptr,
                        bool* wasCancelled = nullptr);

}  // namespace hv
#endif
