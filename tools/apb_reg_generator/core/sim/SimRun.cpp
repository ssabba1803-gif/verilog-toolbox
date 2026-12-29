#include "sim/SimRunner.h"
#include <QDir>
#include <QTemporaryDir>
#include <atomic>
#include "SimTools.h"
#include "generator/VerilogGenerator.h"
#include "sim/SimRunInternal.h"
#include "sim/SimTbGenerator.h"

namespace apb {
namespace sim {
namespace {
// 취소로 중단한 실행 결과.
SimRunResult cancelledResult() {
  SimRunResult res;
  res.ran = true;
  res.cancelled = true;
  res.pass = false;
  res.title = QStringLiteral("시뮬레이션 중단");
  res.log = QStringLiteral("사용자가 시뮬레이션을 중단했습니다.");
  return res;
}
}  // namespace

SimRunResult runLocalSimulation(const RtlDesign& design,
                                const QString& moduleName, int timeoutMs,
                                const std::atomic<bool>* cancel) {
  SimRunResult res;
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (!tools.ok) { return missingToolsResult(); }
  res.ran = true;
  if (cancel != nullptr && cancel->load()) { return cancelledResult(); }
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
  const toolbox::SimProcResult comp = toolbox::runSimProcessCancelable(
      tools.iverilog, {"-g2001", "-o", outPath, rtlPath, tbPath},
      dir.path(), timeoutMs, cancel);
  if (comp.cancelled) { return cancelledResult(); }
  if (!comp.ok) {
    res.timedOut = comp.timedOut;
    res.title = "시뮬레이션 FAIL (컴파일 실패)";
    res.log = "iverilog 컴파일 실패\n" + comp.output.trimmed();
    return res;
  }
  const toolbox::SimProcResult run = toolbox::runSimProcessCancelable(
      tools.vvp, {outPath}, dir.path(), timeoutMs, cancel);
  if (run.cancelled) { return cancelledResult(); }
  res.log = run.output;
  fillSimCounts(res);
  const bool passMarker = run.output.contains("APB_SIM_PASS") &&
      !run.output.contains("APB_SIM_FAIL") &&
      !run.output.contains("APB_SIM_TIMEOUT");
  res.pass = run.ok && passMarker;
  res.timedOut = run.timedOut;
  res.title = res.pass ? "시뮬레이션 PASS" : "시뮬레이션 FAIL";
  const QString head = QString("module %1 · checks=%2 · errors=%3\n")
      .arg(moduleName).arg(res.checks).arg(res.errors);
  res.log = (res.pass ? "PASS\n" : "FAIL\n") + head + "\n" +
      run.output.trimmed();
  return res;
}

}  // namespace sim
}  // namespace apb
