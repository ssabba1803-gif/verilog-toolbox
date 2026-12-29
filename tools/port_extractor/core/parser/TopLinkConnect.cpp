#include "TopLinkConnect.h"

#ifdef VPE_HAS_SLANG
#include <algorithm>
#include <string>
#include <utility>
#include <vector>
#include "TopLinkConnectInternal.h"

namespace vpe {
namespace topdetail {

namespace {
bool isTopPortType(const std::string& t) {
  return t == "input" || t == "output" || t == "inout";
}
}  // namespace

void fillConnectedTo(const std::vector<InstanceNets>& all,
                     TopInstanceLink& link, const toplogic::Db* db) {
  const InstanceNets* self = findInst(all, link.path);
  for (TopPortLink& p : link.ports) {
    p.connectedTo.clear();
    p.checkNote.clear();
    p.checkInfo = TopCheckInfo();
    if (isTopPortType(p.topType)) {
      p.connectedTo = "Top 포트";
      continue;
    }
    if (p.topType != "wire" && p.topType != "reg") { continue; }
    if (self == nullptr) { continue; }
    const PortNets* pn = findPort(*self, p.portName);
    if (pn == nullptr || pn->refs.empty()) { continue; }
    std::vector<std::string> parts;
    std::vector<const InstanceNets*> hits;
    for (const InstanceNets& other : all) {
      if (&other == self) { continue; }
      if (sharesNet(*pn, other)) { hits.push_back(&other); }
    }
    std::sort(hits.begin(), hits.end(), byLine);
    for (const InstanceNets* h : hits) { parts.push_back(h->path); }
    toplogic::Matched m;
    if (db != nullptr) { toplogic::matchRefs(*db, pn->refs, m); }
    applyLogicToPort(m, all, link.path, parts, p);
    if (parts.empty()) {
      p.connectedTo = "미연결";
      continue;
    }
    std::string joined;
    for (size_t i = 0; i < parts.size(); ++i) {
      if (i > 0) { joined += ", "; }
      joined += parts[i];
    }
    p.connectedTo = joined;
  }
}

}  // namespace topdetail
}  // namespace vpe
#endif
