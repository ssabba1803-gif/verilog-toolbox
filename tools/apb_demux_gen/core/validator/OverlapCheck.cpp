#include "validator/OverlapCheck.h"
#include <algorithm>
#include <QHash>
#include "validator/RowChecks.h"

namespace apb_demux {
namespace {

constexpr int kMaxOverlapPairs = 1000;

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

void addSub(PairHit& h, const QString& sub) {
  if (!h.subs.contains(sub)) { h.subs.append(sub); }
}

// 정렬된 순서에서 앞 구간의 end 최댓값(prefix max)으로 겹칠 수 없는 i를
// 건너뛴다. (j,i) 쌍은 해시로 찾고, 보고 쌍이 상한을 넘으면 capped=true.
void scanGroup(const DemuxResult& res, const QString& sub,
               QVector<PairHit>& hits, QHash<quint64, int>& pairIndex,
               bool& capped) {
  QVector<int> idxs;
  for (int idx : res.groups.value(sub)) {
    if (usableRange(res.rows.at(idx))) { idxs.append(idx); }
  }
  const QVector<int> order = sortedGroup(res, idxs);
  QVector<quint16> prefixMax(order.size());
  for (int k = 0; k < order.size(); ++k) {
    const quint16 e = res.rows.at(order.at(k)).end;
    prefixMax[k] = (k == 0) ? e : qMax(prefixMax.at(k - 1), e);
  }
  for (int j = 0; j < order.size(); ++j) {
    const int rjIdx = order.at(j);
    const quint16 baseJ = res.rows.at(rjIdx).base;
    for (int i = j - 1; i >= 0; --i) {
      if (prefixMax.at(i) < baseJ) { break; }
      const int riIdx = order.at(i);
      if (res.rows.at(riIdx).end < baseJ) { continue; }
      const quint64 key = (static_cast<quint64>(rjIdx) << 32) |
                          static_cast<quint32>(riIdx);
      const auto it = pairIndex.constFind(key);
      if (it != pairIndex.constEnd()) {
        addSub(hits[it.value()], sub);
        continue;
      }
      if (hits.size() >= kMaxOverlapPairs) { capped = true; return; }
      PairHit h;
      h.j = rjIdx;
      h.i = riIdx;
      addSub(h, sub);
      pairIndex.insert(key, hits.size());
      hits.append(h);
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

void addCapIssue(DemuxResult& res) {
  Issue e;
  e.column = QStringLiteral("BASE");
  e.message = QString("주소 겹침이 %1쌍을 넘어 처음 %1쌍만 표시합니다 "
                      "(생성 차단)").arg(kMaxOverlapPairs);
  e.note = QStringLiteral("겹침 다수");
  e.cause = QString("주소 범위가 겹치는 행 쌍이 %1쌍을 넘습니다.")
                .arg(kMaxOverlapPairs);
  e.action = QStringLiteral("같은 SubTop 안에서 BASE/END 범위가 겹치지 "
                            "않게 나누세요.");
  res.issues.append(e);
}

}  // namespace

void markOverlaps(DemuxResult& res) {
  QVector<PairHit> hits;
  QHash<quint64, int> pairIndex;
  bool capped = false;
  for (const QString& sub : res.subTops) {
    scanGroup(res, sub, hits, pairIndex, capped);
    if (capped) { break; }
  }
  for (const PairHit& h : hits) { flagPair(res, h); }
  if (capped) { addCapIssue(res); }
}

}  // namespace apb_demux
