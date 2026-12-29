#include "verify/VerifyCompare.h"
namespace top::verify {
namespace cmpdetail {

int expectedBitsOfInstance(const ExpectedTable& exp, const QString& inst) {
  int sum = 0;
  for (const ExpPort& p : exp.ports) {
    if (p.instance != inst || p.kind == QLatin1String("top_logic")) {
      continue;
    }
    if (p.widthKnown) { sum += p.width; }
  }
  return sum;
}

const ActualPort* findPort(const ActualInstance& ai, const QString& name) {
  for (const ActualPort& p : ai.ports) {
    if (p.name == name) { return &p; }
  }
  return nullptr;
}

void addInstanceRow(VerifyResult& res, const QString& inst,
                    const QString& moduleName, const QString& message,
                    const QString& expected, const QString& actual,
                    int bits) {
  VerifyRow r;
  r.status = Status::Missing;
  r.instance = inst;
  r.moduleName = moduleName;
  r.kind = QStringLiteral("instance");
  r.message = message;
  r.expected = expected;
  r.actual = actual;
  r.bitCount = bits;
  addRow(res, r);
}

void addExtraPorts(const ExpectedTable& exp, const ActualInstance& ai,
                   VerifyResult& res) {
  for (const ActualPort& ap : ai.ports) {
    if (exp.hasPort.contains(ai.name + "#" + ap.name)) { continue; }
    VerifyRow r;
    r.status = Status::Extra;
    r.instance = ai.name;
    r.moduleName = ai.moduleName;
    r.port = ap.name;
    r.dir = ap.dir;
    r.kind = QStringLiteral("extra");
    r.expected = QStringLiteral("(엑셀 행 없음)");
    r.actual = actualRangeText(ap, 0, ap.width - 1);
    r.message = QStringLiteral("엑셀에 없는 포트 연결");
    r.topLine = ap.line;
    r.bitCount = ap.width;
    addRow(res, r);
  }
}

}  // namespace cmpdetail
}  // namespace top::verify

namespace top::verify {

QString bitText(int hi, int lo) {
  if (hi < 0) { return QString(); }
  if (hi == lo) { return QString("[%1]").arg(hi); }
  return QString("[%1:%2]").arg(hi).arg(lo);
}

void addRow(VerifyResult& res, const VerifyRow& row) {
  res.statusRows[statusIndex(row.status)] += 1;
  if (row.status == Status::Pass) {
    res.passBits += row.bitCount;
    res.checkedBits += row.bitCount;
  } else if (row.status == Status::Manual) {
    res.manualCount += 1;
  } else if (row.status == Status::Skip) {
    res.skipCount += 1;
  } else {
    res.failCount += 1;
    res.checkedBits += row.bitCount;
  }
  res.rows.append(row);
}

}  // namespace top::verify
