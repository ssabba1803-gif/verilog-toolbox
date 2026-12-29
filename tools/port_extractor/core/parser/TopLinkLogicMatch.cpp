#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>
#include "TopLinkLogicInternal.h"

namespace vpe {
namespace toplogic {
namespace {

bool overlaps(const topdetail::NetRef& r, const Finding& f) {
  if (r.lo < 0 || f.lo < 0) { return true; }
  return r.lo <= f.hi && f.lo <= r.hi;
}

bool refsOverlap(const topdetail::NetRef& r, const ReadRef& rd) {
  if (rd.lo < 0 || r.lo < 0) { return true; }
  return rd.lo <= r.hi && r.lo <= rd.hi;
}

bool earlier(const Finding* a, const Finding* b) {
  if (a == nullptr) { return true; }
  if (a->line != b->line) { return a->line < b->line; }
  return a->file < b->file;
}

void takeReader(Matched& out, const Finding& f) {
  if (out.hasReader && !earlier(&f, out.reader)) { return; }
  out.reader = &f;
  out.hasReader = true;
}

void takeDriver(Matched& out, const Finding& f) {
  if (out.hasDriver && !earlier(&f, out.driver)) { return; }
  out.driver = &f;
  out.hasDriver = true;
}

}  // namespace

void matchRefs(const Db& db, const RefList& refs, Matched& out) {
  for (const topdetail::NetRef& ref : refs) {
    const auto it = db.byPath.find(ref.symPath);
    if (it == db.byPath.end()) { continue; }
    for (const Finding& f : it->second) {
      if (!overlaps(ref, f)) { continue; }
      if (f.kind == "read") {
        takeReader(out, f);
        continue;
      }
      takeDriver(out, f);
    }
  }
}

std::string aliasText(const Finding& f, const NetList& all,
                      const std::string& selfPath) {
  for (const ReadRef& rd : f.reads) {
    for (const topdetail::InstanceNets& inst : all) {
      if (inst.path == selfPath) { continue; }
      for (const topdetail::PortNets& p : inst.ports) {
        if (p.direction != "output") { continue; }
        for (const topdetail::NetRef& r : p.refs) {
          if (r.symPath != rd.symPath) { continue; }
          if (!refsOverlap(r, rd)) { continue; }
          return rd.text + " ← " + inst.path;
        }
      }
    }
  }
  return "";
}

}  // namespace toplogic
}  // namespace vpe
#endif  // VPE_HAS_SLANG
