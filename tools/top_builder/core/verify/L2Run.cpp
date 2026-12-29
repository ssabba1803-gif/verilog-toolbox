#include <QRegularExpression>
#include "verify/L2Internal.h"
#include <QStringList>
#include "verify/L2Verify.h"
namespace top::verify::l2detail {

void parseRunLog(const QString& log, L2Result& res) {
  static const QRegularExpression sum(
      "L2_SUMMARY: PASS (\\d+) FAIL (\\d+)");
  static const QRegularExpression cls(
      "L2_CLASS (CONST|NET): PASS (\\d+) FAIL (\\d+)");
  const auto m = sum.match(log);
  if (!m.hasMatch()) {
    res.pass = false;
    res.statusText = QStringLiteral("FAIL (no summary)");
    res.errorText = res.statusText;
    return;
  }
  res.passChecks = m.captured(1).toInt();
  res.failChecks = m.captured(2).toInt();
  auto it = cls.globalMatch(log);
  while (it.hasNext()) {
    const auto c = it.next();
    if (c.captured(1) == QLatin1String("CONST")) {
      res.constPass = c.captured(2).toInt();
      res.constFail = c.captured(3).toInt();
    } else {
      res.netPass = c.captured(2).toInt();
      res.netFail = c.captured(3).toInt();
    }
  }
  res.pass = res.failChecks == 0 && res.passChecks > 0 &&
             log.contains("L2_RESULT: PASS");
  res.statusText = QString("%1 — PASS %2 FAIL %3")
      .arg(res.pass ? "PASS" : "FAIL").arg(res.passChecks)
      .arg(res.failChecks);
  if (!res.pass) {
    res.errorText = res.failChecks > 0
        ? QString("L2 시뮬레이션 실패 %1건").arg(res.failChecks)
        : QStringLiteral("L2 검사가 한 건도 실행되지 않았습니다");
  }
}

L2Result markCancelled(L2Result res, const QString& output) {
  res.cancelled = true;
  res.pass = false;
  res.log = output;
  res.statusText = QStringLiteral("CANCELLED");
  res.errorText.clear();
  return res;
}

L2Result runL2FromTemp(L2Result res, const QString& topPath,
                       const QString& tbPath, const QString& simPath,
                       const QString& workDir,
                       const toolbox::SimTools& tools, int timeoutMs,
                       const std::atomic<bool>* cancel) {
  const toolbox::SimProcResult comp = toolbox::runSimProcessCancelable(
      tools.iverilog, {"-g2001", "-o", simPath, topPath, tbPath},
      workDir, timeoutMs, cancel);
  if (comp.cancelled) { return markCancelled(res, comp.output); }
  if (!comp.ok) {
    res.pass = false;
    res.log = comp.output;
    res.statusText = comp.timedOut ? QStringLiteral("FAIL (timeout)")
                                   : QStringLiteral("FAIL (compile)");
    res.errorText = res.statusText;
    return res;
  }
  const toolbox::SimProcResult run = toolbox::runSimProcessCancelable(
      tools.vvp, {simPath}, workDir, timeoutMs, cancel);
  if (run.cancelled) { return markCancelled(res, run.output); }
  res.log = run.output;
  if (!run.ok) {
    res.pass = false;
    res.statusText = run.timedOut ? QStringLiteral("FAIL (timeout)")
                                  : QStringLiteral("FAIL (sim run)");
    res.errorText = res.statusText;
    return res;
  }
  parseRunLog(run.output, res);
  return res;
}

}  // namespace top::verify::l2detail

namespace top::verify {

QString l2ReportText(const L2Result& r) {
  QStringList out;
  out << "Top Builder L2 스텁 연결 시뮬레이션 보고서";
  out << "Top: " + r.topModule;
  QString verdict = "FAIL";
  if (r.pass) { verdict = "PASS"; }
  else if (r.skipped) { verdict = "SKIP"; }
  else if (!r.ran) { verdict = "EMITTED"; }
  out << "판정: " + verdict;
  out << QString("검사: PASS %1 · 실패 %2 (CONST %3/%4, NET %5/%6)")
             .arg(r.passChecks).arg(r.failChecks)
             .arg(r.constPass).arg(r.constFail)
             .arg(r.netPass).arg(r.netFail);
  out << QString("구동 그룹: %1 · 건너뛴 비트(NC/수동/미상): %2")
             .arg(r.driverGroups).arg(r.skippedBits);
  if (!r.tbFileName.isEmpty()) { out << "TB 파일: " + r.tbFileName; }
  out << "상태: " + r.statusText;
  if (!r.unresolvedNotes.isEmpty()) {
    out << "폭 미상: " + r.unresolvedNotes.join(", ");
  }
  if (!r.errorText.isEmpty()) { out << "오류: " + r.errorText; }
  if (!r.log.trimmed().isEmpty()) {
    out << "--- 시뮬레이터 로그 ---";
    out << r.log.trimmed();
  }
  return out.join("\n") + "\n";
}

}  // namespace top::verify
