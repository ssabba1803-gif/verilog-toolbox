#include <QStringList>
#include "verify/L2Verify.h"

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
