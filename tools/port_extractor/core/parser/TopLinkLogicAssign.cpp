#ifdef VPE_HAS_SLANG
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

std::string trimSpaces(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && s[a] == ' ') { ++a; }
  while (b > a && s[b - 1] == ' ') { --b; }
  return s.substr(a, b - a);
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

bool underRoot(const std::string& path, const std::string& root) {
  return path.size() > root.size() &&
         path.compare(0, root.size(), root) == 0 &&
         path[root.size()] == '.';
}

bool sameFinding(const Finding& a, const Finding& b) {
  return a.kind == b.kind && a.srcKind == b.srcKind && a.line == b.line &&
         a.file == b.file && a.symPath == b.symPath &&
         a.lo == b.lo && a.hi == b.hi;
}

std::string spacedAssign(const std::string& s) {
  const size_t eq = s.find('=');
  if (eq == std::string::npos) { return s; }
  const bool le = eq > 0 && s[eq - 1] == '<';
  const std::string lhs = trimSpaces(s.substr(0, le ? eq - 1 : eq));
  const std::string rhs = trimSpaces(s.substr(eq + 1));
  return lhs + (le ? " <= " : " = ") + rhs;
}

}  // namespace toplogic
}  // namespace vpe
#endif  // VPE_HAS_SLANG
