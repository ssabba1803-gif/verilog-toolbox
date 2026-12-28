#include <map>
#include <string>
#include <utility>
#include "FolderTopInternal.h"
#include "PipelineInternal.h"
#include "../file_guard/TextFile.h"
#include "../parser/PortExtractor.h"

namespace vpe {
namespace {
const std::string& textOf(const std::string& path,
                          std::map<std::string, std::string>& cache) {
  auto it = cache.find(path);
  if (it != cache.end()) { return it->second; }
  std::string text;
  readAllBytes(path, text);
  return cache.emplace(path, std::move(text)).first->second;
}
}  // namespace

void buildFolderModulePorts(const FolderTopRaw& raw,
                            const ExtractConfig& cfg, FolderTopPlan& plan) {
  const std::map<std::string, long long> defInts =
      pipeline::defineInts(cfg.defines);
  std::map<std::string, std::string> texts;
  for (const RawModule& rm : raw.modules) {
    FolderModulePorts mp;
    mp.file = rm.sourceFile;
    mp.moduleName = rm.name;
    mp.topLevel = !rm.instantiatedByOther;
    const ModuleInfo mi = extractModulePorts(
        rm, textOf(rm.sourceFile, texts), cfg.parameterOverrides, defInts, "");
    mp.ports = mi.ports;
    plan.modulePorts.push_back(std::move(mp));
  }
}

}  // namespace vpe
