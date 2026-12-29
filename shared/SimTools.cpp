#include "SimTools.h"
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
  SimProcResult res;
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
  const bool finished = proc.waitForFinished(qMax(timeoutMs, 1));
  if (!finished) {
    res.timedOut = true;
    proc.kill();
    proc.waitForFinished(2000);
  }
  res.output = QString::fromUtf8(proc.readAll());
  res.exitCode = proc.exitCode();
  res.ok = finished && !res.timedOut &&
      proc.exitStatus() == QProcess::NormalExit && res.exitCode == 0;
  return res;
}

}  // namespace toolbox
