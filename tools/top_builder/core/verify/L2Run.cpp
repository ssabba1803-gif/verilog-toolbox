#include <QRegularExpression>
#include "verify/L2Internal.h"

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
  res.pass = res.failChecks == 0 && log.contains("L2_RESULT: PASS");
  res.statusText = QString("%1 — PASS %2 FAIL %3")
      .arg(res.pass ? "PASS" : "FAIL").arg(res.passChecks)
      .arg(res.failChecks);
  if (!res.pass) {
    res.errorText = QString("L2 시뮬레이션 실패 %1건").arg(res.failChecks);
  }
}

L2Result runL2FromTemp(L2Result res, const QString& topPath,
                       const QString& tbPath, const QString& simPath,
                       const QString& workDir,
                       const toolbox::SimTools& tools, int timeoutMs) {
  const toolbox::SimProcResult comp = toolbox::runSimProcess(
      tools.iverilog, {"-g2001", "-o", simPath, topPath, tbPath},
      workDir, timeoutMs);
  if (!comp.ok) {
    res.pass = false;
    res.log = comp.output;
    res.statusText = comp.timedOut ? QStringLiteral("FAIL (timeout)")
                                   : QStringLiteral("FAIL (compile)");
    res.errorText = res.statusText;
    return res;
  }
  const toolbox::SimProcResult run =
      toolbox::runSimProcess(tools.vvp, {simPath}, workDir, timeoutMs);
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
