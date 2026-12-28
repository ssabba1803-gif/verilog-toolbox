#include <string>
#include <vector>
#include "TopLinkLogicInternal.h"
#include "TopLinkInternal.h"

namespace vpe {
namespace toplogic {
namespace {

void toReads(const std::vector<topdetail::NetRef>& refs,
             const std::string& root, std::vector<ReadRef>& out) {
  for (const topdetail::NetRef& r : refs) {
    if (!underRoot(r.symPath, root)) { continue; }
    ReadRef rr;
    rr.symPath = r.symPath;
    rr.lo = r.lo;
    rr.hi = r.hi;
    rr.text = relName(r.symPath, root) + bitsText(r.lo, r.hi);
    out.push_back(rr);
  }
}

Finding baseFinding(const Loc& loc, const std::string& kind,
                    const std::string& head) {
  Finding f;
  f.kind = kind;
  f.file = loc.file;
  f.fileBase = loc.base;
  f.topFile = loc.topFile;
  f.line = loc.line;
  f.endLine = loc.endLine;
  f.headText = head;
  return f;
}

}  // namespace

void pushFinding(Ctx& c, const Finding& f) {
  auto& list = c.db->byPath[f.symPath];
  for (const Finding& x : list) {
    if (sameFinding(x, f)) { return; }
  }
  list.push_back(f);
}

void addAssignExpr(Ctx& c, const slang::ast::AssignmentExpression& a,
                   bool procedural, const Loc& loc, const std::string& kind,
                   const std::string& head) {
  (void)procedural;
  std::vector<topdetail::NetRef> lhs;
  std::vector<topdetail::NetRef> rhs;
  topdetail::collectConnRefs(a.left(), lhs);
  topdetail::collectConnRefs(a.right(), rhs);
  const std::string expr = spacedAssign(topdetail::connText(a));
  std::vector<ReadRef> reads;
  toReads(rhs, c.rootPath, reads);
  for (const topdetail::NetRef& r : lhs) {
    if (!underRoot(r.symPath, c.rootPath)) { continue; }
    Finding f = baseFinding(loc, kind, head);
    f.symPath = r.symPath;
    f.netName = relName(r.symPath, c.rootPath);
    f.lo = r.lo;
    f.hi = r.hi;
    f.bitsText = bitsText(r.lo, r.hi);
    f.exprText = expr;
    f.reads = reads;
    pushFinding(c, f);
  }
  for (const ReadRef& rd : reads) {
    Finding f = baseFinding(loc, "read", head);
    f.srcKind = kind;
    f.symPath = rd.symPath;
    f.netName = relName(rd.symPath, c.rootPath);
    f.lo = rd.lo;
    f.hi = rd.hi;
    f.bitsText = bitsText(rd.lo, rd.hi);
    f.exprText = expr;
    pushFinding(c, f);
  }
}

}  // namespace toplogic
}  // namespace vpe
