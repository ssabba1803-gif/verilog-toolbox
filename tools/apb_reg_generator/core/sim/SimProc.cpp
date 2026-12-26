#include "sim/SimRunInternal.h"
#include <QFile>
#include <QProcess>
#include <QRegularExpression>

namespace apb {
namespace sim {

bool writeSimText(const QString& path, const QString& text) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) { return false; }
  const QByteArray data = text.toUtf8();
  return file.write(data) == data.size();
}

ProcOut runSimTool(const QString& program, const QStringList& args,
                   const QString& workDir, int timeoutMs) {
  ProcOut out;
  QProcess proc;
  proc.setWorkingDirectory(workDir);
  proc.start(program, args);
  if (!proc.waitForStarted(10000)) {
    out.started = false;
    out.text = QString("프로세스를 시작하지 못했습니다: %1").arg(program);
    return out;
  }
  if (!proc.waitForFinished(timeoutMs)) {
    out.timedOut = true;
    proc.kill();
    proc.waitForFinished(2000);
    out.text = QString("시간 초과(%1 ms)로 중단했습니다: %2")
                   .arg(timeoutMs).arg(program);
    return out;
  }
  out.text = QString::fromLocal8Bit(proc.readAllStandardOutput()) +
             QString::fromLocal8Bit(proc.readAllStandardError());
  out.ok = proc.exitStatus() == QProcess::NormalExit &&
      proc.exitCode() == 0;
  return out;
}

void fillSimCounts(SimRunResult& res) {
  static const QRegularExpression re(
      QStringLiteral("APB_SIM_RESULT checks=(\\d+) errors=(\\d+)"));
  const QRegularExpressionMatch m = re.match(res.log);
  if (!m.hasMatch()) { return; }
  res.checks = m.captured(1).toInt();
  res.errors = m.captured(2).toInt();
}

}  // namespace sim
}  // namespace apb
