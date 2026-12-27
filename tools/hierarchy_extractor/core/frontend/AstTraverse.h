#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/HierarchyTypes.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/InstanceSymbols.h>
namespace hv {

struct TraverseOutput {
  std::vector<HierarchyNode> nodes;
  std::vector<std::string> undefinedModules;
  std::map<std::string, int> moduleInstanceCounts;
};

void traverseTop(const slang::ast::InstanceSymbol& top,
                 const slang::SourceManager& sm,
                 const std::string& rootDir,
                 TraverseOutput& out);
void finalizeChildren(std::vector<HierarchyNode>& nodes);

}  // namespace hv
#endif
