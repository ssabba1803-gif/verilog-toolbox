#include "TopLinkFpga.h"
#include <string>
#include <vector>
#include "../validator/DiagnosticMapper.h"

namespace vpe {
namespace {

void addFpgaDiag(TopSlangOutcome& sl, const TopSlangRequest& req,
                 const std::string& code, const std::string& msg) {
  const std::string file =
      req.topOrigFiles.empty() ? std::string() : req.topOrigFiles[0];
  Diagnostic d = makeDiag(Severity::Warning, "Top 연동", file, 0, 0, msg,
                          "USE_FPGA ON/OFF 차이를 직접 확인하세요");
  d.code = code;
  sl.diagnostics.push_back(d);
}

const TopInstanceLink* findInst(const ModuleTopLink& link,
                                const std::string& path) {
  for (const TopInstanceLink& inst : link.instances) {
    if (inst.path == path) { return &inst; }
  }
  return nullptr;
}

const TopPortLink* findPort(const TopInstanceLink& inst,
                            const std::string& name) {
  for (const TopPortLink& p : inst.ports) {
    if (p.portName == name) { return &p; }
  }
  return nullptr;
}

void compareInstance(TopSlangOutcome& sl, const ModuleTopLink& onLink,
                     TopInstanceLink& inst, const TopSlangRequest& req) {
  const TopInstanceLink* onInst = findInst(onLink, inst.path);
  if (onInst == nullptr) {
    addFpgaDiag(sl, req, "vpe-top-fpga-inst",
        "인스턴스 '" + inst.path + "'가 USE_FPGA ON에서 사라져 역추출하지 "
        "않았습니다");
    return;
  }
  for (TopPortLink& p : inst.ports) {
    const TopPortLink* op = findPort(*onInst, p.portName);
    if (op == nullptr) {
      p.useFpga = "NO_PORT";
      continue;
    }
    if (op->netName == p.netName) {
      p.useFpga = p.netName;
      continue;
    }
    if (op->netName.empty()) {
      addFpgaDiag(sl, req, "vpe-top-fpga-empty",
          "포트 '" + inst.path + "." + p.portName + "'의 USE_FPGA ON 연결이 "
          "비어 있어 역추출하지 않았습니다");
      continue;
    }
    if (p.netName == "NC" || p.netName.empty()) { p.netName = "-"; }
    if (p.topType.empty()) { p.topType = op->topType; }
    p.useFpga = op->netName;
  }
}

}  // namespace

void runFpgaCompare(TopSlangOutcome& sl, const TopSlangRequest& req) {
  if (!sl.slangLinked || !sl.fatalError.empty()) { return; }
  if (req.opts.defines.count("USE_FPGA") > 0) { return; }
  if (req.topText.find("USE_FPGA") == std::string::npos) { return; }
  TopSlangRequest req2 = req;
  req2.opts.defines["USE_FPGA"] = "1";
  const TopSlangOutcome on = collectTopLinks(req2);
  if (!on.slangLinked || !on.fatalError.empty() ||
      on.links.size() != sl.links.size()) {
    addFpgaDiag(sl, req, "vpe-top-fpga-parse",
        "USE_FPGA ON 해석에 실패해 USE_FPGA 열 역추출을 건너뛰었습니다");
    return;
  }
  for (size_t i = 0; i < sl.links.size(); ++i) {
    ModuleTopLink& link = sl.links[i];
    for (TopInstanceLink& inst : link.instances) {
      compareInstance(sl, on.links[i], inst, req);
    }
  }
}

}  // namespace vpe
