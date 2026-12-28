#include <string>
#include "TopLinkLogicInternal.h"
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/symbols/PortSymbols.h>

namespace vpe {
namespace toplogic {
namespace {
using namespace slang;
using namespace slang::ast;

struct Collector : ASTVisitor<Collector, true, true> {
  Ctx& c;
  const InstanceSymbol& root;
  const SourceManager& sm;
  const TopSlangRequest& req;

  Collector(Ctx& ctx, const InstanceSymbol& r)
      : c(ctx), root(r), sm(*ctx.sm), req(*ctx.req) {}

  void handle(const InstanceSymbol& inst) {
    if (&inst == &root) { visitDefault(inst); }
  }

  void handle(const ProceduralBlockSymbol& blk) {
    const std::string kind = blockKindOf(blk);
    if (kind.empty()) { return; }
    const Statement& body = blk.getBody();
    const int endLine =
        static_cast<int>(sm.getLineNumber(body.sourceRange.end()));
    const Loc loc = locOf(sm, req, blk.location, endLine);
    const std::string line = lineTextAt(sm, blk.location);
    std::string head = "always_comb";
    if (kind == "ff") { head = alwaysHeadOf(line); }
    if (kind == "comb" &&
        blk.procedureKind == ProceduralBlockKind::Always) {
      head = alwaysHeadOf(line);
    }
    c.inBlock = true;
    c.blockKind = kind;
    c.blockHead = head;
    c.blockLoc = loc;
    visitDefault(blk);
    c.inBlock = false;
  }

  void handle(const ContinuousAssignSymbol& sym) {
    const Expression& e = sym.getAssignment();
    if (e.kind != ExpressionKind::Assignment) { return; }
    const AssignmentExpression& a = e.as<AssignmentExpression>();
    const SourceLocation s = a.sourceRange.start();
    const int endLine = static_cast<int>(sm.getLineNumber(a.sourceRange.end()));
    const Loc loc = locOf(sm, req, s, endLine);
    addAssignExpr(c, a, false, loc, "assign", "assign");
  }

  void handle(const AssignmentExpression& e) {
    if (!c.inBlock) { return; }
    addAssignExpr(c, e, true, c.blockLoc, c.blockKind, c.blockHead);
  }
};

}  // namespace

Db collectLogic(const InstanceSymbol& root, const SourceManager& sm,
                const TopSlangRequest& req) {
  Db db;
  Ctx c;
  c.sm = &sm;
  c.req = &req;
  c.db = &db;
  c.rootPath = root.getHierarchicalPath();
  collectTopPorts(root, db, c.rootPath);
  Collector col(c, root);
  col.visit(root);
  return db;
}

}  // namespace toplogic
}  // namespace vpe
