#pragma once
#include <string>
#include <vector>
#include "../types/HierarchyTypes.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/Compilation.h>
namespace hv {
void collectModuleDefs(const slang::ast::Compilation& comp,
                       const slang::SourceManager& sm,
                       const std::string& rootDir,
                       std::vector<ModuleDef>& defs,
                       std::vector<std::string>& duplicates);
}  // namespace hv
#endif
