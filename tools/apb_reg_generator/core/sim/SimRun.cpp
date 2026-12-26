#include "sim/SimRunner.h"
#include <QDir>
#include <QTemporaryDir>
#include "generator/VerilogGenerator.h"
#include "sim/SimRunInternal.h"
#include "sim/SimTbGenerator.h"

namespace apb {
namespace sim {

SimRunResult runLocalSimulation(const RtlDesign& design,
                                const QString& moduleName, int timeoutMs) {
  SimRunResult res;
  const SimTools tools = locateSimTools();
  if (!tools.ok) { return missingToolsResult(); }
  res.ran = true;
  QTemporaryDir dir(QDir::tempPath() + "/vpe_apb_sim_XXXXXX");
  if (!dir.isValid()) {
    res.title = "시뮬레이션 실행 불가";
    res.log = "임시 폴더를 만들 수 없어 시뮬레이션을 실행할 수 없습니다.";
    return res;
  }
  const QString rtlPath = dir.filePath(moduleName + ".v");
  const QString tbPath = dir.filePath(moduleName + "_tb.v");
  const QString outPath = dir.filePath(moduleName + ".sim");
  const bool wrote = writeSimText(rtlPath,
      VerilogGenerator::generate(design, moduleName)) &&
      writeSimText(tbPath, buildBitTestbench(design, moduleName));
  if (!wrote) {
    res.title = "시뮬레이션 실행 불가";
    res.log = "임시 폴더에 RTL/테스트벤치 파일을 쓰지 못했습니다.";
    return res;
  }
  const ProcOut comp = runSimTool(tools.iverilog,
      {"-g2001", "-o", outPath, rtlPath, tbPath}, dir.path(), timeoutMs);
  if (!comp.ok) {
    res.timedOut = comp.timedOut;
    res.title = "시뮬레이션 FAIL (컴파일 실패)";
    res.log = "iverilog 컴파일 실패\n" + comp.text.trimmed();
    return res;
  }
  const ProcOut run = runSimTool(tools.vvp, {outPath}, dir.path(),
                                 timeoutMs);
  res.log = run.text;
  fillSimCounts(res);
  const bool passMarker = run.text.contains("APB_SIM_PASS") &&
      !run.text.contains("APB_SIM_FAIL") &&
      !run.text.contains("APB_SIM_TIMEOUT");
  res.pass = run.ok && passMarker;
  res.timedOut = run.timedOut;
  res.title = res.pass ? "시뮬레이션 PASS" : "시뮬레이션 FAIL";
  const QString head = QString("module %1 · checks=%2 · errors=%3\n")
      .arg(moduleName).arg(res.checks).arg(res.errors);
  res.log = (res.pass ? "PASS\n" : "FAIL\n") + head + "\n" +
      run.text.trimmed();
  return res;
}

}  // namespace sim
}  // namespace apb
