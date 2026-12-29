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

struct PairHit {
  int j = 0;
  int i = 0;
  QStringList subs;
};

int findPair(const QVector<PairHit>& hits, int j, int i) {
  for (int k = 0; k < hits.size(); ++k) {
    if (hits.at(k).j == j && hits.at(k).i == i) { return k; }
  }
  return -1;
}

void addPair(QVector<PairHit>& hits, int j, int i, const QString& sub) {
  const int at = findPair(hits, j, i);
  if (at < 0) {
    PairHit h;
    h.j = j;
    h.i = i;
    h.subs << sub;
    hits.append(h);
    return;
  }
  PairHit& h = hits[at];
  if (!h.subs.contains(sub)) { h.subs.append(sub); }
}

void scanGroup(const DemuxResult& res, const QString& sub,
               QVector<PairHit>& hits) {
  QVector<int> idxs;
  for (int idx : res.groups.value(sub)) {
    if (usableRange(res.rows.at(idx))) { idxs.append(idx); }
  }
  const QVector<int> order = sortedGroup(res, idxs);
  for (int j = 0; j < order.size(); ++j) {
    for (int i = 0; i < j; ++i) {
      const Row& rj = res.rows.at(order.at(j));
      const Row& ri = res.rows.at(order.at(i));
      if (rj.base <= ri.end) { addPair(hits, order.at(j), order.at(i), sub); }
    }
  }
}

void flagPair(DemuxResult& res, const PairHit& h) {
  const Row& rj = res.rows.at(h.j);
  const Row& ri = res.rows.at(h.i);
  const QString label = h.subs.join(QStringLiteral(", "));
  const QString msg =
      QString("%1 · %2 (%3) — %4 · %5 (%6)와 주소 범위가 겹칩니다 "
              "(생성 차단)")
          .arg(label, rj.algorithm, rj.rangeText())
          .arg(label, ri.algorithm, ri.rangeText());
  const QString cause =
      QString("SubTop '%1' 안에서 %2 (%3)와 %4 (%5) 범위가 겹칩니다.")
          .arg(label, rj.algorithm, rj.rangeText())
          .arg(ri.algorithm, ri.rangeText());
  vdetail::addRowError(res, h.j, QStringLiteral("BASE"), msg,
      QString("겹침: %1").arg(ri.algorithm), cause,
      QStringLiteral("같은 SubTop 안에서 BASE/END 범위가 겹치지 않게 "
                     "나누세요."));
}

}  // namespace

void markOverlaps(DemuxResult& res) {
  QVector<PairHit> hits;
  for (const QString& sub : res.subTops) { scanGroup(res, sub, hits); }
  for (const PairHit& h : hits) { flagPair(res, h); }
}

}  // namespace apb_demux
