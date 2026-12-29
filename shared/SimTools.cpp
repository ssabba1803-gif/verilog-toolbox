#include "SimTools.h"
#include <QElapsedTimer>
#include <QProcess>
#include <QStandardPaths>

namespace toolbox {

SimTools locateSimTools() {
  SimTools tools;
  tools.iverilog = QStandardPaths::findExecutable("iverilog");
  tools.vvp = QStandardPaths::findExecutable("vvp");
  tools.verilator = QStandardPaths::findExecutable("verilator");
  tools.ok = !tools.iverilog.isEmpty() && !tools.vvp.isEmpty();
  tools.hasVerilator = !tools.verilator.isEmpty();
  return tools;
}

QString missingToolsMessage() {
  return QStringLiteral(
      "이 PC에 Icarus Verilog(iverilog/vvp)가 없어 시뮬레이션을 실행할 수 "
      "없습니다.\n무료 설치: OSS CAD Suite 또는 Icarus Verilog");
}

SimProcResult runSimProcess(const QString& program, const QStringList& args,
                            const QString& workDir, int timeoutMs) {
  return runSimProcessCancelable(program, args, workDir, timeoutMs, nullptr);
}

SimProcResult runSimProcessCancelable(const QString& program,
    const QStringList& args, const QString& workDir, int timeoutMs,
    const std::atomic<bool>* cancel) {
  SimProcResult res;
  if (cancel != nullptr && cancel->load()) {
    res.cancelled = true;
    return res;
  }
  if (program.isEmpty()) {
    res.started = false;
    return res;
  }
  QProcess proc;
  proc.setProcessChannelMode(QProcess::MergedChannels);
  if (!workDir.isEmpty()) { proc.setWorkingDirectory(workDir); }
  proc.start(program, args);
  if (!proc.waitForStarted(5000)) {
    res.started = false;
    res.output = proc.errorString();
    return res;
  }
  const int limit = qMax(timeoutMs, 1);
  QElapsedTimer timer;
  timer.start();
  bool finished = false;
  bool timedOut = false;
  bool cancelled = false;
  while (!finished) {
    finished = proc.waitForFinished(20);
    if (finished) { break; }
    cancelled = cancel != nullptr && cancel->load();
    timedOut = timer.elapsed() >= limit;
    if (!cancelled && !timedOut) { continue; }
    proc.kill();
    proc.waitForFinished(2000);
    break;
  }
  res.timedOut = timedOut;
  res.cancelled = cancelled;
  res.output = QString::fromUtf8(proc.readAll());
  res.exitCode = proc.exitCode();
  res.ok = finished && !res.timedOut && !res.cancelled &&
      proc.exitStatus() == QProcess::NormalExit && res.exitCode == 0;
  return res;
}

}  // namespace toolbox
