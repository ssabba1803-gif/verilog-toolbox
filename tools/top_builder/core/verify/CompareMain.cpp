#include "verify/CompareShared.h"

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
