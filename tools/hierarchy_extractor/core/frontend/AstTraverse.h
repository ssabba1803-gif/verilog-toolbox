#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/HierarchyTypes.h"
#include "../types/ProgressTypes.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/InstanceSymbols.h>
namespace hv {

struct TraverseOutput {
  std::vector<HierarchyNode> nodes;
  std::vector<std::string> undefinedModules;
  std::map<std::string, int> moduleInstanceCounts;
  const ExtractCallbacks* cb = nullptr;  // 진행 보고·취소 확인용
  bool cancelled = false;
};

void traverseTop(const slang::ast::InstanceSymbol& top,
                 const slang::SourceManager& sm,
                 const std::string& rootDir,
                 TraverseOutput& out);
void finalizeChildren(std::vector<HierarchyNode>& nodes);

}  // namespace hv
#endif
