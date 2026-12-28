#include "TopCandidates.h"
#ifdef HIER_HAS_SLANG
#include <algorithm>
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/symbols/CompilationUnitSymbols.h>

namespace hv {
namespace {

// 한 최상위 인스턴스 아래에 몇 개의 하위 인스턴스가 있는지 센다.
struct Counter : public slang::ast::ASTVisitor<Counter, true, false> {
  int count = 0;
  void handle(const slang::ast::InstanceSymbol& sym) {
    ++count;
    visitDefault(sym);
  }
};

}  // namespace

void collectTopCandidates(const slang::ast::RootSymbol& root,
                          std::vector<std::string>& names,
                          std::vector<int>& counts) {
  std::vector<std::pair<std::string, int>> items;
  for (const slang::ast::InstanceSymbol* top : root.topInstances) {
    Counter c;
    c.visit(*top);
    items.push_back({std::string(top->name), c.count - 1});
  }
  std::sort(items.begin(), items.end(),
            [](const auto& a, const auto& b) {
              if (a.second != b.second) { return a.second > b.second; }
              return a.first < b.first;
            });
  names.clear();
  counts.clear();
  for (const auto& it : items) {
    names.push_back(it.first);
    counts.push_back(it.second);
  }
}

}  // namespace hv
#endif
