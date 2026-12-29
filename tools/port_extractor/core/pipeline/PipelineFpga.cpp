#include "PipelineFpga.h"
#include <set>
#include <string>
#include <vector>
#include "PipelineInternal.h"
#include "../validator/DiagnosticMapper.h"

namespace vpe {
namespace pipeline {
namespace {

bool sourcesUseFpga(const PreparedInputs& prep) {
  for (const SourceText& st : prep.sources) {
    if (st.text.find("USE_FPGA") != std::string::npos) { return true; }
  }
  return false;
}

void addFpgaWarning(ExtractResult& res, const std::string& file,
                    const std::string& msg) {
  Diagnostic d = makeDiag(Severity::Warning, "USE_FPGA 점검", file, 0, 0,
                          msg, "USE_FPGA ON/OFF 차이를 직접 확인하세요.");
  d.code = "vpe-use-fpga";
  res.diagnostics.push_back(d);
}

}  // namespace

void applyUseFpgaModulePass(const PreparedInputs& prep, Frontend& frontend,
                            ExtractResult& res) {
  if (res.modules.empty() || !sourcesUseFpga(prep)) { return; }
  if (!prep.defines.empty() && prep.defines.count("USE_FPGA") > 0) { return; }
  FrontendOptions fo;
  fo.utf8Files = prep.utf8Files;
  fo.defines = prep.defines;
  fo.includeDirs = prep.includeDirs;
  fo.defines["USE_FPGA"] = "1";
  FrontendResult on = frontend.run(fo);
  if (!on.ok || !on.fatalError.empty() || on.modules.empty()) {
    addFpgaWarning(res, res.inputFile,
        "USE_FPGA ON 해석에 실패해 ON 전용 포트 판정을 건너뛰었습니다");
    return;
  }
  for (ModuleInfo& m : res.modules) {
    const RawModule* onMod = nullptr;
    for (const RawModule& rm : on.modules) {
      if (rm.name == m.name) { onMod = &rm; break; }
    }
    std::set<std::string> onNames;
    if (onMod != nullptr) {
      for (const RawPort& rp : onMod->ports) { onNames.insert(rp.name); }
    }
    for (PortInfo& p : m.ports) {
      if (onMod != nullptr && onNames.count(p.name) > 0) { continue; }
      if (!p.useFpga.empty()) { continue; }
      p.useFpga = "NO_PORT";
    }
  }
}

}  // namespace pipeline
}  // namespace vpe
