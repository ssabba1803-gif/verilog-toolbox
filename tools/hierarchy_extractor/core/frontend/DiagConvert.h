#pragma once
#include <string>
#include <vector>
#include "../types/HierarchyTypes.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/Compilation.h>
namespace hv {
void convertDiagnostics(slang::ast::Compilation& comp,
                        const slang::SourceManager& sm,
                        const std::string& rootDir,
                        std::vector<DiagnosticItem>& out);
}  // namespace hv
#endif
