#include "TopLinkConnect.h"

#ifdef VPE_HAS_SLANG
#include <algorithm>
#include <string>
#include <utility>
#include <vector>
#include <slang/ast/symbols/PortSymbols.h>

namespace vpe {
namespace topdetail {
using namespace slang;
using namespace slang::ast;

namespace {
bool refsOverlap(const std::vector<NetRef>& a,
                 const std::vector<NetRef>& b) {
  for (const NetRef& x : a) {
    for (const NetRef& y : b) {
      if (x.symPath != y.symPath) { continue; }
      if (x.lo < 0 || y.lo < 0) { return true; }
      if (x.lo <= y.hi && y.lo <= x.hi) { return true; }
    }
  }
  return false;
}

bool sharesNet(const PortNets& mine, const InstanceNets& other) {
  for (const PortNets& op : other.ports) {
    if (refsOverlap(mine.refs, op.refs)) { return true; }
  }
  return false;
}

const InstanceNets* findInst(const std::vector<InstanceNets>& all,
                             const std::string& path) {
  for (const InstanceNets& n : all) {
    if (n.path == path) { return &n; }
  }
  return nullptr;
}

const PortNets* findPort(const InstanceNets& inst, const std::string& name) {
  for (const PortNets& p : inst.ports) {
    if (p.portName == name) { return &p; }
  }
  return nullptr;
}

bool byLine(const InstanceNets* a, const InstanceNets* b) {
  if (a->line != b->line) { return a->line < b->line; }
  return a->path < b->path;
}

std::string joinPaths(const std::vector<const InstanceNets*>& hits) {
  if (hits.empty()) { return "미연결"; }
  std::string out;
  for (size_t i = 0; i < hits.size(); ++i) {
    if (i > 0) { out += ", "; }
    out += hits[i]->path;
  }
  return out;
}
}  // namespace

void fillConnectedTo(const std::vector<InstanceNets>& all,
                     TopInstanceLink& link) {
  const InstanceNets* self = findInst(all, link.path);
  for (TopPortLink& p : link.ports) {
    p.connectedTo.clear();
    if (p.topType != "wire" || self == nullptr) { continue; }
    const PortNets* pn = findPort(*self, p.portName);
    if (pn == nullptr || pn->refs.empty()) { continue; }
    std::vector<const InstanceNets*> hits;
    for (const InstanceNets& other : all) {
      if (&other == self) { continue; }
      if (sharesNet(*pn, other)) { hits.push_back(&other); }
    }
    std::sort(hits.begin(), hits.end(), byLine);
    p.connectedTo = joinPaths(hits);
  }
}
}  // namespace topdetail
}  // namespace vpe
#endif
