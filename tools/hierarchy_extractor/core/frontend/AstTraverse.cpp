#include "AstTraverse.h"
#include "../scan/PathUtil.h"
#include "SlangPath.h"
#include "SlangPhase.h"
#ifdef HIER_HAS_SLANG
#include <algorithm>
#include <slang/text/SourceManager.h>
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/symbols/BlockSymbols.h>
#include <slang/ast/symbols/InstanceSymbols.h>

namespace hv {
namespace {
using namespace slang;
std::string lastSegment(const std::string& path) {
  const size_t dot = path.find_last_of('.');
  return dot == std::string::npos ? path : path.substr(dot + 1);
}
std::string relFile(const SourceManager& sm, const SourceLocation& loc,
                    const std::string& rootDir) {
  return slangRelFile(sm, loc, rootDir);
}
struct Collector : public ast::ASTVisitor<Collector, false, false> {
  const SourceManager& sm;
  const std::string& rootDir;
  TraverseOutput& out;
  std::vector<std::string> stack;
  Collector(const SourceManager& sm_, const std::string& rootDir_,
            TraverseOutput& out_)
      : sm(sm_), rootDir(rootDir_), out(out_) {}
  void fillCommon(HierarchyNode& n, const std::string& path) {
    n.depth = static_cast<int>(stack.size());
    n.fullPath = path;
    n.parent = stack.empty() ? "" : stack.back();
    n.instanceName = lastSegment(path);
  }
  void handle(const ast::InstanceSymbol& inst) {
    if (out.cb && out.cb->cancelled()) { out.cancelled = true; return; }
    const std::string path(inst.getHierarchicalPath());
    HierarchyNode node;
    fillCommon(node, path);
    node.blackbox = false;
    node.moduleName = std::string(inst.getDefinition().name);
    const SourceLocation defLoc = inst.getDefinition().location;
    const std::string defFile = relFile(sm, defLoc, rootDir);
    const SourceLocation loc = defFile.empty() ? inst.location : defLoc;
    node.sourceFile = defFile.empty()
        ? relFile(sm, inst.location, rootDir) : defFile;
    node.sourceLine = static_cast<int>(sm.getLineNumber(loc));
    node.portCount = static_cast<int>(inst.body.getPortList().size());
    out.nodes.push_back(node);
    if (out.nodes.size() % 128 == 1) {
      slangNodes(out.cb, static_cast<int>(out.nodes.size()));
    }
    out.moduleInstanceCounts[node.moduleName]++;
    stack.push_back(path);
    visitDefault(inst);
    stack.pop_back();
  }
  void handle(const ast::GenerateBlockSymbol& block) { visitDefault(block); }
  void handle(const ast::GenerateBlockArraySymbol& arr) { visitDefault(arr); }
  void handle(const ast::UninstantiatedDefSymbol& sym) {
    const std::string path(sym.getHierarchicalPath());
    HierarchyNode node;
    fillCommon(node, path);
    node.blackbox = true;
    node.moduleName = std::string(sym.definitionName);
    node.sourceFile = relFile(sm, sym.location, rootDir);
    node.sourceLine = static_cast<int>(sm.getLineNumber(sym.location));
    node.portCount = static_cast<int>(sym.getPortConnections().size());
    out.nodes.push_back(node);
    const auto& und = out.undefinedModules;
    if (std::find(und.begin(), und.end(), node.moduleName) == und.end()) {
      out.undefinedModules.push_back(node.moduleName);
    }
  }
};
}  // namespace
void traverseTop(const slang::ast::InstanceSymbol& top,
                 const slang::SourceManager& sm,
                 const std::string& rootDir,
                 TraverseOutput& out) {
  Collector collector(sm, rootDir, out);
  collector.visit(top);
  finalizeChildren(out.nodes);
}
}  // namespace hv
#endif
