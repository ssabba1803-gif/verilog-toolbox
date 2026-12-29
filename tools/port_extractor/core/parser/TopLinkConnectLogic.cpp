#include "TopLinkConnectInternal.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>

namespace vpe {
namespace topdetail {
namespace {

std::string aliasForDriver(const toplogic::Finding& f,
                           const std::vector<InstanceNets>& all,
                           const std::string& selfPath) {
  if (f.kind != "assign") { return ""; }
  return toplogic::aliasText(f, all, selfPath);
}

std::string tagWithLoc(const toplogic::Finding& f, bool combined) {
  const std::string tag = toplogic::logicTag(f);
  if (!combined) { return tag; }
  return tag + " " + toplogic::locRangeText(f);
}
}  // namespace

void applyLogicToPort(const toplogic::Matched& m,
                      const std::vector<InstanceNets>& all,
                      const std::string& selfPath,
                      std::vector<std::string>& parts, TopPortLink& p) {
  const bool combined = !parts.empty();
  if (m.hasDriver) {
    parts.push_back(tagWithLoc(*m.driver, combined));
    const std::string alias = aliasForDriver(*m.driver, all, selfPath);
    p.checkNote = toplogic::driverNote(*m.driver, alias);
    p.checkInfo = toplogic::checkInfoOf(*m.driver);
    return;
  }
  if (!m.hasReader) { return; }
  parts.push_back(tagWithLoc(*m.reader, combined));
  p.checkNote = toplogic::readOnlyNote(*m.reader);
  p.checkInfo = toplogic::checkInfoOf(*m.reader);
}

}  // namespace topdetail
}  // namespace vpe
#endif
