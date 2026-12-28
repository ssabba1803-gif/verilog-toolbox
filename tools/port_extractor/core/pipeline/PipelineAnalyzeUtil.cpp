#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
std::vector<std::string> keepModuleNames(const ExtractConfig& cfg,
                                         const FrontendResult& fr) {
  if (!cfg.topModules.empty()) { return cfg.topModules; }
  std::vector<std::string> roots;
  for (const RawModule& m : fr.modules) {
    if (!m.instantiatedByOther) { roots.push_back(m.name); }
  }
  if (roots.size() == 1) { return roots; }
  return {};
}
}  // namespace pipeline
}  // namespace vpe
