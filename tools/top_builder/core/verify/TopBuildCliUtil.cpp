#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStringList>
#include "io/SafeSave.h"
#include "verify/TopBuildCliInternal.h"

namespace top::verify::clidetail {

bool readTextFile(const QString& path, QString& out) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return false; }
  out = QString::fromUtf8(f.readAll());
  return true;
}

bool writeTextFile(const QString& path, const QString& text, QString& err) {
  const QString dir = QFileInfo(path).absolutePath();
  if (!dir.isEmpty()) { QDir().mkpath(dir); }
  return top::saveTextFileSafely(path, text, err);
}

QString l1SummaryLine(const VerifyResult& v) {
  if (!v.fatalError.isEmpty()) { return "L1 검증 오류: " + v.fatalError; }
  return QString("L1 검증 %1 — PASS %2비트 · 실패 %3 · 경고 %4 "
                 "(수동 %5, 미검증 %6)")
      .arg(v.ok ? "PASS" : "FAIL").arg(v.passBits).arg(v.failCount)
      .arg(v.warnCount()).arg(v.manualCount).arg(v.skipCount);
}

QString l2Csv(const L2Result& r) {
  return QString("l2_status,pass_checks,fail_checks,const_pass,"
                 "const_fail,net_pass,net_fail\n\"%1\",%2,%3,%4,%5,%6,%7\n")
      .arg(r.statusText).arg(r.passChecks).arg(r.failChecks)
      .arg(r.constPass).arg(r.constFail).arg(r.netPass).arg(r.netFail);
}

QString cliReportText(bool csv, bool didL1, const VerifyResult& v,
                      const L2Result* l2) {
  if (csv && didL1) { return verifyReportCsv(v); }
  if (csv && l2 != nullptr) { return l2Csv(*l2); }
  if (csv) { return QString(); }
  QStringList parts;
  if (didL1) { parts << verifyReportText(v); }
  if (l2 != nullptr) { parts << l2ReportText(*l2); }
  return parts.join("\n");
}

bool handleCliReport(const QString& reportPath, bool didL1,
                     const VerifyResult& v, const L2Result* l2,
                     QString& err) {
  if (reportPath.isEmpty()) { return true; }
  const bool csv = QFileInfo(reportPath).suffix().toLower() ==
      QLatin1String("csv");
  return writeTextFile(reportPath, cliReportText(csv, didL1, v, l2), err);
}

}  // namespace top::verify::clidetail
