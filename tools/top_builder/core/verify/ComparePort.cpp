#include "verify/VerifyCompare.h"
#include <QHash>
#include <QMap>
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

namespace top::verify {
namespace cmpdetail {

namespace {

void compareInstance(const QString& inst, const QString& moduleName,
                     const QVector<const ExpPort*>& ports,
                     const ActualInstance* ai, const ExpectedTable& exp,
                     VerifyResult& res) {
  const int bits = expectedBitsOfInstance(exp, inst);
  if (ai == nullptr) {
    addInstanceRow(res, inst, moduleName,
        "인스턴스 누락: 모듈 " + moduleName, "인스턴스 " + moduleName,
        "(없음)", bits);
    return;
  }
  if (ai->moduleName != moduleName) {
    addInstanceRow(res, inst, moduleName,
        "모듈명 불일치: 기대 " + moduleName + ", 실제 " + ai->moduleName,
        moduleName, ai->moduleName, bits);
    return;
  }
  for (const ExpPort* p : ports) {
    comparePort(*p, findPort(*ai, p->port), res);
  }
  addExtraPorts(exp, *ai, res);
}

}  // namespace

void compareTopImpl(const ExpectedTable& exp, const RawTop& raw,
                    VerifyResult& res) {
  QHash<QString, const ActualInstance*> byName;
  for (const ActualInstance& ai : raw.instances) {
    byName.insert(ai.name, &ai);
  }
  QMap<QString, QVector<const ExpPort*>> portsByInst;
  for (const ExpPort& p : exp.ports) {
    portsByInst[p.instance].append(&p);
  }
  for (const QString& inst : exp.instanceOrder) {
    compareInstance(inst, exp.instanceModule.value(inst),
                    portsByInst.value(inst), byName.value(inst, nullptr),
                    exp, res);
  }
  for (const ActualInstance& ai : raw.instances) {
    if (exp.instanceModule.contains(ai.name)) { continue; }
    VerifyRow r;
    r.status = Status::Extra;
    r.instance = ai.name;
    r.moduleName = ai.moduleName;
    r.kind = QStringLiteral("instance");
    r.message = "top.v에만 있는 인스턴스: " + ai.moduleName;
    r.actual = ai.moduleName;
    r.topLine = ai.line;
    addRow(res, r);
  }
}

}  // namespace cmpdetail

void compareTop(const ExpectedTable& exp, const RawTop& raw,
                VerifyResult& res) {
  cmpdetail::compareTopImpl(exp, raw, res);
}

}  // namespace top::verify
