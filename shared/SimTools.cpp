#include "SimTools.h"
#include <QElapsedTimer>
#include <QProcess>
#include <QStandardPaths>

namespace toolbox {
namespace {

constexpr int kOutHeadCap = 64 * 1024;      // 앞 64KB 보관
constexpr int kOutTailCap = 1024 * 1024;    // 뒤 1MB 보관

// 실행 중 출력을 실시간으로 받아 앞/뒤만 남기고 나머지는 버린다.
class CappedCapture {
 public:
  void append(const QByteArray& chunk) {
    if (chunk.isEmpty()) { return; }
    total_ += static_cast<qint64>(chunk.size());
    const int room = kOutHeadCap - static_cast<int>(head_.size());
    const int take = qMax(0, qMin(room, chunk.size()));
    head_.append(chunk.constData(), take);
    appendTail(chunk.mid(take));
  }
  QString text() const {
    if (total_ <= kOutHeadCap + kOutTailCap) {
      return QString::fromUtf8(head_ + tail_);
    }
    const qint64 omitted = total_ - head_.size() - tail_.size();
    const QString note = QStringLiteral("\n... 출력 %1바이트 생략 ...\n")
                             .arg(omitted);
    return QString::fromUtf8(head_) + note + QString::fromUtf8(tail_);
  }

 private:
  void appendTail(const QByteArray& chunk) {
    if (chunk.isEmpty()) { return; }
    tail_.append(chunk);
    if (tail_.size() > kOutTailCap) {
      tail_.remove(0, tail_.size() - kOutTailCap);
    }
  }
  QByteArray head_;
  QByteArray tail_;
  qint64 total_ = 0;
};

}  // namespace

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
  CappedCapture capture;
  const int limit = qMax(timeoutMs, 1);
  QElapsedTimer timer;
  timer.start();
  bool finished = false;
  bool timedOut = false;
  bool cancelled = false;
  while (!finished) {
    finished = proc.waitForFinished(20);
    capture.append(proc.readAll());
    if (finished) { break; }
    cancelled = cancel != nullptr && cancel->load();
    timedOut = timer.elapsed() >= limit;
    if (!cancelled && !timedOut) { continue; }
    proc.kill();
    proc.waitForFinished(2000);
    capture.append(proc.readAll());
    break;
  }
  capture.append(proc.readAll());
  res.timedOut = timedOut;
  res.cancelled = cancelled;
  res.output = capture.text();
  res.exitCode = proc.exitCode();
  res.ok = finished && !res.timedOut && !res.cancelled &&
      proc.exitStatus() == QProcess::NormalExit && res.exitCode == 0;
  return res;
}

}  // namespace toolbox
