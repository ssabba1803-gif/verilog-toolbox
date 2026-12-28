#include "FolderBatchInternal.h"
#include <string>
#include <vector>
#include "../exporter/SaveName.h"
#include "../file_guard/PathUtil.h"
#include "PipelineInternal.h"

namespace vpe {
namespace batch {
bool sameFolderPath(const std::string& a, const std::string& b) {
  return !a.empty() && !b.empty() && pathKey(a) == pathKey(b);
}

void appendTopSupport(const std::vector<std::string>& inputs,
                      const std::string& file, const std::string& topFile,
                      ExtractConfig& cfg) {
  for (const std::string& f : inputs) {
    if (sameFolderPath(f, file) || sameFolderPath(f, topFile)) { continue; }
    cfg.topSupportFiles.push_back(f);
  }
}

bool hasTopInstanceFor(const std::vector<FolderTopInstance>& insts,
                       const std::string& file) {
  for (const FolderTopInstance& i : insts) {
    if (sameFolderPath(i.sourceFile, file)) { return true; }
  }
  return false;
}

// 한 파일을 Top 매칭 인스턴스 하나로 추출한다(기본 이름 = 인스턴스 경로).
bool runTopInstance(const std::string& file, const FolderTopInstance& inst,
                    const ExtractConfig& base, const BatchTopOptions& top,
                    const std::vector<std::string>& inputs, Frontend& fe,
                    const std::string& tempBase, const std::string& stamp,
                    std::set<std::string>& used, BatchItemResult& item) {
  ExtractConfig cfg = base;
  cfg.inputFiles = {file};
  cfg.allowSvExtension = true;
  cfg.topFile = top.topFile;
  cfg.topModules = {inst.moduleName};
  cfg.topInstanceChoice[inst.moduleName] = inst.instancePath;
  cfg.outputName.clear();
  appendTopSupport(inputs, file, top.topFile, cfg);
  ExtractResult res = analyzeInputs(cfg, fe, tempBase, nullptr);
  if (res.status == "error" || res.modules.empty()) {
    describeError(res, item);
    return false;
  }
  const std::string dir = pipeline::outDirOf(cfg, res.inputFile);
  const std::string name =
      uniqueBaseName(dir, sanitizeFileStem(inst.instancePath), used);
  std::string err;
  if (!saveSingleXlsx(cfg, res, name, stamp, item.outputXlsx, err)) {
    item.error = err;
    item.hint = "출력 폴더 권한과 Excel 파일 잠김 여부를 확인하세요.";
    item.kind = "env";
    return false;
  }
  item.ok = true;
  item.outputBase = name;
  item.instancePath = inst.instancePath;
  item.moduleName = res.modules[0].name;
  item.portCount = static_cast<int>(res.modules[0].ports.size());
  describeWarnings(res, item);
  return true;
}

// Top에 인스턴스되지 않은 파일은 Top 연동 없이 기본 이름으로 추출한다.
bool runDefaultFile(const std::string& file, const ExtractConfig& base,
                    Frontend& fe, const std::string& tempBase,
                    const std::string& stamp, std::set<std::string>& used,
                    BatchItemResult& item) {
  ExtractConfig cfg = base;
  cfg.inputFiles = {file};
  cfg.allowSvExtension = true;
  cfg.topFile.clear();
  cfg.topModules.clear();
  cfg.topInstanceChoice.clear();
  cfg.topSupportFiles.clear();
  cfg.outputName.clear();
  ExtractResult res = analyzeInputs(cfg, fe, tempBase, nullptr);
  return tryExtractOne(cfg, res, stamp, used, item);
}
}  // namespace batch
}  // namespace vpe
