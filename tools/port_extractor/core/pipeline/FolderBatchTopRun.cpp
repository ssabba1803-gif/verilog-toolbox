#include "FolderBatch.h"
#include <set>
#include <string>
#include <vector>
#include "FolderBatchInternal.h"

namespace vpe {
namespace {
void addOutcome(bool ok, BatchResult& out) {
  if (ok) { ++out.success; } else { ++out.failed; }
}
}  // namespace

BatchResult extractBatchWithTop(const std::vector<std::string>& inputs,
                                const ExtractConfig& baseConfig,
                                const BatchTopOptions& topOpts,
                                Frontend& frontend,
                                const std::string& tempBase,
                                const std::string& stamp,
                                const BatchProgressFn& progress) {
  BatchResult out;
  if (inputs.empty()) {
    out.error = "일괄 추출할 파일이 선택되지 않았습니다.";
    return out;
  }
  std::vector<std::string> work;
  for (const std::string& f : inputs) {
    if (batch::sameFolderPath(f, topOpts.topFile) &&
        !batch::hasTopInstanceFor(topOpts.instances, f)) {
      continue;  // Top 기준 파일(Top 모듈만 있는 파일)은 제외한다.
    }
    work.push_back(f);
  }
  const int total = static_cast<int>(work.size());
  std::set<std::string> used;
  for (int i = 0; i < total; ++i) {
    const std::string& input = work[static_cast<size_t>(i)];
    std::vector<FolderTopInstance> mine;
    for (const FolderTopInstance& inst : topOpts.instances) {
      if (batch::sameFolderPath(inst.sourceFile, input)) {
        mine.push_back(inst);
      }
    }
    if (mine.empty()) {
      BatchItemResult item;
      item.input = input;
      const bool ok = batch::runDefaultFile(input, baseConfig, frontend,
                                            tempBase, stamp, used, item);
      addOutcome(ok, out);
      out.items.push_back(item);
    } else {
      for (const FolderTopInstance& inst : mine) {
        BatchItemResult item;
        item.input = input;
        const bool ok = batch::runTopInstance(input, inst, baseConfig,
            topOpts, inputs, frontend, tempBase, stamp, used, item);
        addOutcome(ok, out);
        out.items.push_back(item);
      }
    }
    if (progress) { progress(i + 1, total, input); }
  }
  out.ok = true;
  return out;
}
}  // namespace vpe
