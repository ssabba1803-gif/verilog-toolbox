#include "FolderBatch.h"
#include <set>
#include "../exporter/SheetNames.h"
#include "FolderBatchInternal.h"
#include "PipelineInternal.h"

namespace vpe {
namespace batch {
bool tryExtractOne(const ExtractConfig& cfg, ExtractResult& res,
                   const std::string& stamp, std::set<std::string>& used,
                   BatchItemResult& item) {
  if (res.status == "error" || res.modules.empty()) {
    describeError(res, item);
    return false;
  }
  const std::string dir = pipeline::outDirOf(cfg, res.inputFile);
  const std::string base =
      uniqueBaseName(dir, outputBaseName(item.input), used);
  std::string err;
  if (!saveSingleXlsx(cfg, res, base, stamp, item.outputXlsx, err)) {
    item.error = err;
    item.hint = "출력 폴더 권한과 Excel 파일 잠김 여부를 확인하세요.";
    item.kind = "env";
    return false;
  }
  item.ok = true;
  item.outputBase = base;
  item.moduleName = res.modules[0].name;
  item.portCount = static_cast<int>(res.modules[0].ports.size());
  describeWarnings(res, item);
  return true;
}
}  // namespace batch

BatchResult extractBatch(const std::vector<std::string>& inputs,
                         const ExtractConfig& baseConfig, Frontend& frontend,
                         const std::string& tempBase,
                         const std::string& stamp,
                         const BatchProgressFn& progress) {
  BatchResult out;
  if (inputs.empty()) {
    out.error = "일괄 추출할 파일이 선택되지 않았습니다.";
    return out;
  }
  const int total = static_cast<int>(inputs.size());
  std::set<std::string> used;
  for (int i = 0; i < total; ++i) {
    const std::string& input = inputs[static_cast<size_t>(i)];
    BatchItemResult item;
    item.input = input;
    ExtractConfig cfg = baseConfig;
    cfg.inputFiles = {input};
    cfg.allowSvExtension = true;  // 폴더 일괄은 .sv도 Verilog 소스로 검사
    ExtractResult res = analyzeInputs(cfg, frontend, tempBase, nullptr);
    if (batch::tryExtractOne(cfg, res, stamp, used, item)) {
      ++out.success;
    } else {
      ++out.failed;
    }
    out.items.push_back(item);
    if (progress) { progress(i + 1, total, input); }
  }
  out.ok = true;
  return out;
}
}  // namespace vpe
