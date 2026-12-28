#include "TopLinkConnectInternal.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>

namespace vpe {
namespace topdetail {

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

const PortNets* findPort(const InstanceNets& inst,
                         const std::string& name) {
  for (const PortNets& p : inst.ports) {
    if (p.portName == name) { return &p; }
  }
  return nullptr;
}

bool byLine(const InstanceNets* a, const InstanceNets* b) {
  if (a->line != b->line) { return a->line < b->line; }
  return a->path < b->path;
}

}  // namespace topdetail
}  // namespace vpe
#endif
