#include "TopLinkApply.h"
#include <cstddef>
#include <map>
#include <string>

namespace vpe {
namespace {
const TopInstanceLink* chosen(const ModuleTopLink& link) {
  if (link.instances.empty()) { return nullptr; }
  int idx = link.selected;
  if (idx < 0 || idx >= static_cast<int>(link.instances.size())) { idx = 0; }
  return &link.instances[static_cast<size_t>(idx)];
}

void selectByPath(ModuleTopLink& link, const std::string& path) {
  for (size_t i = 0; i < link.instances.size(); ++i) {
    if (link.instances[i].path == path) {
      link.selected = static_cast<int>(i);
      return;
    }
  }
}

void clampSelected(ModuleTopLink& link) {
  const int n = static_cast<int>(link.instances.size());
  if (link.selected < 0 || link.selected >= n) { link.selected = 0; }
}

void pickChosen(ModuleTopLink& link,
                const std::map<std::string, std::string>& choices) {
  if (link.instances.empty()) { return; }
  auto it = choices.find(link.moduleName);
  if (it != choices.end()) { selectByPath(link, it->second); }
  clampSelected(link);
}
}  // namespace

void applyTopLink(const ModuleTopLink& link, ModuleInfo& module) {
  const TopInstanceLink* inst = chosen(link);
  for (PortInfo& p : module.ports) {
    p.topNetName.clear();
    p.topType.clear();
    p.connectedTo.clear();
    p.checkNote.clear();
    p.checkInfo = TopCheckInfo();
    p.concatItems.clear();
    if (inst == nullptr) { continue; }
    for (const TopPortLink& tp : inst->ports) {
      if (tp.portName != p.name) { continue; }
      p.topNetName = tp.netName;
      p.topType = tp.topType;
      p.connectedTo = tp.connectedTo;
      p.checkNote = tp.checkNote;
      p.checkInfo = tp.checkInfo;
      p.concatItems = tp.concatItems;
      if (!tp.useFpga.empty()) { p.useFpga = tp.useFpga; }
      break;
    }
  }
}

void selectAndApplyTop(ExtractResult& res,
                       const std::map<std::string, std::string>& choices) {
  for (ModuleTopLink& link : res.topLinks) {
    pickChosen(link, choices);
    for (ModuleInfo& m : res.modules) {
      if (m.name == link.moduleName) { applyTopLink(link, m); }
    }
  }
}
}  // namespace vpe
