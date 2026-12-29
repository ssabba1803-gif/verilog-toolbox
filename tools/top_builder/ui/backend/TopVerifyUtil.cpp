#include "backend/TopVerifyUtil.h"

namespace verifyui {
namespace {
using top::verify::Status;
using top::verify::VerifyResult;
using top::verify::VerifyRow;
}  // namespace

bool matchesFilter(const VerifyRow& row, const QString& f) {
  if (f == "fail") { return top::verify::statusIsFail(row.status); }
  if (f == "manual") { return row.status == Status::Manual; }
  if (f == "skip") { return row.status == Status::Skip; }
  if (f == "pass") { return row.status == Status::Pass; }
  return true;
}

QVariantMap rowMap(const VerifyRow& row) {
  QVariantMap m;
  m.insert("status", top::verify::statusKey(row.status));
  m.insert("label", top::verify::statusLabel(row.status));
  m.insert("isFail", top::verify::statusIsFail(row.status));
  m.insert("isWarn",
           row.status == Status::Manual || row.status == Status::Skip);
  m.insert("port", row.port);
  m.insert("portBits", row.portBits);
  const QString base = row.instance.isEmpty()
      ? row.port : row.instance + "." + row.port;
  m.insert("target", base + (row.port.isEmpty() ? "" : row.portBits));
  m.insert("expected", row.expected);
  m.insert("actual", row.actual);
  m.insert("message", row.message);
  m.insert("where", row.file.isEmpty() ? QString()
      : QString("%1 · %2행").arg(row.file).arg(row.excelRow));
  m.insert("topLine", row.topLine);
  m.insert("bits", row.bitCount);
  return m;
}

QString summaryLine(const VerifyResult& v) {
  if (!v.fatalError.isEmpty()) { return "L1 검증 오류: " + v.fatalError; }
  return QString("L1 검증 %1 — PASS %2비트 · 실패 %3 · 경고 %4 · %5 ms")
      .arg(v.ok ? "PASS" : "FAIL").arg(v.passBits).arg(v.failCount)
      .arg(v.warnCount()).arg(v.elapsedMs);
}

}  // namespace verifyui
