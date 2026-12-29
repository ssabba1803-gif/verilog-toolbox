#include "verify/CompareShared.h"

namespace top::verify {
namespace cmpdetail {

void comparePort(const ExpPort& e, const ActualPort* ap, VerifyResult& res) {
  VerifyRow base = baseRow(e);
  if (e.kind == QLatin1String("top_logic")) {
    base.status = Status::Manual;
    base.expected = QStringLiteral("Top 로직 연결");
    base.message = QStringLiteral("점검 열: Top 로직 연결 — 수동 확인 필요");
    base.bitCount = e.widthKnown ? e.width : 0;
    addRow(res, base);
    return;
  }
  if (!e.widthKnown) {
    base.status = Status::Skip;
    base.expected = e.rawWidth;
    base.message = QString("파라미터 폭 미상('%1') — 미검증(SKIP)")
        .arg(e.rawWidth);
    addRow(res, base);
    return;
  }
  if (ap == nullptr) {
    base.status = Status::Missing;
    base.expected = QStringLiteral("포트 연결");
    base.message = QStringLiteral("top.v 인스턴스에 이 포트 연결이 없습니다.");
    base.bitCount = e.width;
    addRow(res, base);
    return;
  }
  base.topLine = ap->line;
  if (e.dir != ap->dir) {
    base.status = Status::Dir;
    base.expected = e.dir;
    base.actual = ap->dir;
    base.message = QStringLiteral("포트 방향 불일치");
    base.bitCount = e.width;
    addRow(res, base);
    return;
  }
  if (e.width != ap->width || ap->exprMismatch) {
    base.status = Status::Width;
    base.expected = QString("%1비트").arg(e.width);
    base.actual = QString("%1비트").arg(ap->width);
    base.message = QStringLiteral("포트/연결 식 폭 불일치");
    base.bitCount = e.width;
    addRow(res, base);
    return;
  }
  const int w = e.width;
  int lo = 0;
  while (lo < w) {
    const Status st = bitStatus(e, ap->bits.value(lo), lo);
    int hi = lo;
    while (hi + 1 < w) {
      const Status nx = bitStatus(e, ap->bits.value(hi + 1), hi + 1);
      if (nx != st) { break; }
      if (st == Status::Pass &&
          passToken(e, hi + 1) != passToken(e, lo)) { break; }
      ++hi;
    }
    VerifyRow r = base;
    r.status = st;
    r.portBits = bitText(hi, lo);
    r.bitCount = hi - lo + 1;
    r.expected = expectedRangeText(e, lo, hi);
    r.actual = actualRangeText(*ap, lo, hi);
    if (st != Status::Pass) { r.message = failMessage(st, e, *ap, lo); }
    addRow(res, r);
    lo = hi + 1;
  }
}

}  // namespace cmpdetail
}  // namespace top::verify
