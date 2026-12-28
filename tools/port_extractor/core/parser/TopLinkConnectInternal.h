#pragma once
#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>
#include "TopLinkConnect.h"
#include "TopLinkLogicInternal.h"

namespace vpe {
namespace topdetail {

bool refsOverlap(const std::vector<NetRef>& a,
                 const std::vector<NetRef>& b);
bool sharesNet(const PortNets& mine, const InstanceNets& other);
const InstanceNets* findInst(const std::vector<InstanceNets>& all,
                             const std::string& path);
const PortNets* findPort(const InstanceNets& inst, const std::string& name);
bool byLine(const InstanceNets* a, const InstanceNets* b);
void applyLogicToPort(const toplogic::Matched& m,
                      const std::vector<InstanceNets>& all,
                      const std::string& selfPath,
                      std::vector<std::string>& parts, TopPortLink& p);

}  // namespace topdetail
}  // namespace vpe
#endif
