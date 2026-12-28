#pragma once
#include "SlangRunOnce.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/Compilation.h>

namespace hv {

// 컴파일된 AST에서 진단·모듈 정의·계층·연결을 뽑는다(취소 확인 포함).
void collectCompilation(slang::ast::Compilation& comp,
                        const SlangInput& in, const std::string& wantTop,
                        bool forceTop, RunOnceResult& res,
                        const ExtractCallbacks* cb);

}  // namespace hv
#endif
