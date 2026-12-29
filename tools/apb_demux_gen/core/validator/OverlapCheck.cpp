#include "validator/OverlapCheck.h"
#include <algorithm>
#include "validator/RowChecks.h"

namespace apb_demux {
namespace {

bool usableRange(const Row& r) {
  return r.baseOk && r.endOk && r.base <= r.end;
}

QVector<int> sortedGroup(const DemuxResult& res, QVector<int> idxs) {
  std::sort(idxs.begin(), idxs.end(), [&res](int a, int b) {
    const Row& ra = res.rows.at(a);
    const Row& rb = res.rows.at(b);
    if (ra.base != rb.base) { return ra.base < rb.base; }
    return ra.excelRow < rb.excelRow;
  });
  return idxs;
}

void flagPair(DemuxResult& res, int j, int i) {
  const Row& rj = res.rows.at(j);
  const Row& ri = res.rows.at(i);
  const QString msg =
      QString("%1 · %2 (%3) — %4 · %5 (%6)와 주소 범위가 겹칩니다 "
              "(생성 차단)")
          .arg(rj.subTop, rj.algorithm, rj.rangeText())
          .arg(ri.subTop, ri.algorithm, ri.rangeText());
  vdetail::addRowError(res, j, QStringLiteral("BASE"), msg,
      QString("겹침: %1").arg(ri.algorithm),
      QString("같은 SubTop '%1' 안에서 %2 (%3)와 %4 (%5) 범위가 겹칩니다.")
          .arg(rj.subTop, rj.algorithm, rj.rangeText())
          .arg(ri.algorithm, ri.rangeText()),
      QStringLiteral("같은 SubTop 안에서 BASE/END 범위가 겹치지 않게 "
                     "나누세요."));
}

}  // namespace

void markOverlaps(DemuxResult& res) {
  for (auto it = res.groups.constBegin(); it != res.groups.constEnd(); ++it) {
    QVector<int> idxs;
    for (int idx : it.value()) {
      if (usableRange(res.rows.at(idx))) { idxs.append(idx); }
    }
    const QVector<int> order = sortedGroup(res, idxs);
    for (int j = 0; j < order.size(); ++j) {
      for (int i = 0; i < j; ++i) {
        const Row& rj = res.rows.at(order.at(j));
        const Row& ri = res.rows.at(order.at(i));
        if (rj.base <= ri.end) { flagPair(res, order.at(j), order.at(i)); }
      }
    }
  }
}

}  // namespace apb_demux
