#include "verify/VerifyCompare.h"
#include <QStringList>
namespace top::verify {
namespace reportdetail {

QString whereText(const VerifyRow& r) {
  QStringList parts;
  if (!r.file.isEmpty()) {
    parts << QString("%1:%2").arg(r.file).arg(r.excelRow);
  }
  if (r.topLine > 0) { parts << QString("top.v:%1").arg(r.topLine); }
  return parts.join(" · ");
}

QString rowLine(const VerifyRow& r) {
  QString target = r.instance;
  if (!r.port.isEmpty()) { target += "." + r.port; }
  target += r.portBits;
  QStringList parts;
  parts << QString("[%1]").arg(statusKey(r.status));
  parts << target;
  if (!r.expected.isEmpty()) { parts << ("기대: " + r.expected); }
  if (!r.actual.isEmpty()) { parts << ("실제: " + r.actual); }
  const QString where = whereText(r);
  if (!where.isEmpty()) { parts << where; }
  if (!r.message.isEmpty()) { parts << r.message; }
  return parts.join(" | ");
}

}  // namespace reportdetail

QString verifyReportText(const VerifyResult& r) {
  QStringList out;
  out << "Top Builder L1 정적 왕복 검증 보고서";
  out << "Top: " + r.topName;
  out << QString("판정: %1").arg(r.ok ? "PASS" : "FAIL");
  out << QString("인스턴스: %1 · 검사 비트: %2 · PASS: %3 · 실패: %4 · "
                 "경고: %5 (수동: %6, 미검증: %7)")
             .arg(r.instanceCount).arg(r.checkedBits).arg(r.passBits)
             .arg(r.failCount).arg(r.warnCount()).arg(r.manualCount)
             .arg(r.skipCount);
  out << QString("소요: %1 ms").arg(r.elapsedMs);
  if (!r.fatalError.isEmpty()) { out << "치명 오류: " + r.fatalError; }
  QStringList counts;
  for (int i = 0; i < kStatusCount; ++i) {
    const Status s = static_cast<Status>(i);
    counts << QString("%1=%2").arg(statusKey(s)).arg(r.statusRows[i]);
  }
  out << "판정별 행 수: " + counts.join(" ") << "";
  for (const VerifyRow& row : r.rows) {
    out << reportdetail::rowLine(row);
  }
  return out.join("\n") + "\n";
}

}  // namespace top::verify

namespace top::verify {
namespace csvdetail {

QString quote(const QString& field) {
  QString out = field;
  out.replace("\"", "\"\"");
  return "\"" + out + "\"";
}

QString joinRow(const QStringList& fields) {
  QStringList out;
  for (const QString& f : fields) { out << quote(f); }
  return out.join(",");
}

}  // namespace csvdetail

QString verifyReportCsv(const VerifyResult& r) {
  QStringList out;
  out << "status,instance,module,port,dir,port_bits,expected,actual,"
         "message,excel_file,excel_row,top_line,bits";
  for (const VerifyRow& row : r.rows) {
    QStringList f;
    f << statusKey(row.status) << row.instance << row.moduleName
      << row.port << row.dir << row.portBits << row.expected << row.actual
      << row.message << row.file << QString::number(row.excelRow)
      << QString::number(row.topLine) << QString::number(row.bitCount);
    out << csvdetail::joinRow(f);
  }
  return out.join("\n") + "\n";
}

}  // namespace top::verify
