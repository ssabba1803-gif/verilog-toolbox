#include "verify/VerifyCompare.h"
namespace top::verify {
namespace cmpdetail {

QString netAt(const QString& net, int bit) {
  return QString("%1[%2]").arg(net).arg(bit);
}

QString expectedBitText(const ExpPort& e, int b) {
  if (e.openNc) { return QStringLiteral("NC"); }
  if (b >= 0 && b < e.bitConst.size() && !e.bitConst[b].isEmpty()) {
    return e.bitRaw.size() > b && !e.bitRaw[b].isEmpty()
        ? e.bitRaw[b] : ("상수 " + e.bitConst[b]);
  }
  if (b < 0 || b >= e.netName.size()) { return QString(); }
  return netAt(e.netName[b], e.netBit[b]);
}

QString actualBitText(const ConnBit& b) {
  if (b.kind == ConnBit::Net) { return netAt(b.net, b.bit); }
  if (b.kind == ConnBit::Const) { return "상수 " + b.constNorm; }
  return QStringLiteral("(없음)");
}

bool sameRawConst(const ExpPort& e, int lo, int hi) {
  if (e.bitRaw.size() <= lo || e.bitRaw[lo].isEmpty()) { return false; }
  for (int b = lo + 1; b <= hi; ++b) {
    if (e.bitRaw[b] != e.bitRaw[lo]) { return false; }
  }
  return true;
}

QString expectedRangeText(const ExpPort& e, int lo, int hi) {
  if (e.openNc) { return QStringLiteral("NC"); }
  if (lo == hi) { return expectedBitText(e, lo); }
  if (lo < 0 || hi >= e.netName.size()) { return expectedBitText(e, lo); }
  const QString c0 = e.bitConst[lo];
  if (!c0.isEmpty() && sameRawConst(e, lo, hi)) { return e.bitRaw[lo]; }
  bool allNet = c0.isEmpty();
  for (int b = lo + 1; b <= hi; ++b) {
    if (e.netName[b] != e.netName[lo]) { allNet = false; }
  }
  if (!allNet) { return expectedBitText(e, hi) + " …"; }
  int mn = e.netBit[lo];
  int mx = e.netBit[lo];
  for (int b = lo + 1; b <= hi; ++b) {
    mn = qMin(mn, e.netBit[b]);
    mx = qMax(mx, e.netBit[b]);
  }
  return e.netName[lo] + bitText(mx, mn);
}

QString actualRangeText(const ActualPort& ap, int lo, int hi) {
  const ConnBit c0 = ap.bits.value(lo);
  if (lo == hi) { return actualBitText(c0); }
  bool same = true;
  for (int b = lo + 1; b <= hi; ++b) {
    const ConnBit c = ap.bits.value(b);
    if (c.kind != c0.kind || c.net != c0.net) { same = false; }
  }
  if (!same) { return actualBitText(c0) + " …"; }
  if (c0.kind == ConnBit::None) { return QStringLiteral("(없음)"); }
  if (c0.kind == ConnBit::Const) { return "상수 " + c0.constNorm; }
  int mn = c0.bit;
  int mx = c0.bit;
  for (int b = lo + 1; b <= hi; ++b) {
    mn = qMin(mn, ap.bits.value(b).bit);
    mx = qMax(mx, ap.bits.value(b).bit);
  }
  return c0.net + bitText(mx, mn);
}

}  // namespace cmpdetail
}  // namespace top::verify

namespace top::verify {
namespace cmpdetail {

VerifyRow baseRow(const ExpPort& e) {
  VerifyRow r;
  r.instance = e.instance;
  r.moduleName = e.moduleName;
  r.port = e.port;
  r.dir = e.dir;
  r.kind = e.kind;
  r.file = e.file;
  r.excelRow = e.excelRow;
  return r;
}

Status constBitStatus(const QString& norm, const ConnBit& ab) {
  if (ab.kind == ConnBit::None) { return Status::Missing; }
  if (ab.kind == ConnBit::Net) { return Status::Const; }
  return ab.constNorm == norm ? Status::Pass : Status::Const;
}

Status bitStatus(const ExpPort& e, const ConnBit& ab, int b) {
  if (e.openNc) {
    return ab.kind == ConnBit::None ? Status::Pass : Status::Extra;
  }
  if (!e.bitConst[b].isEmpty()) {
    return constBitStatus(e.bitConst[b], ab);
  }
  if (ab.kind == ConnBit::None) { return Status::Missing; }
  if (ab.kind == ConnBit::Const) { return Status::Const; }
  if (ab.net != e.netName[b]) { return Status::Net; }
  if (ab.bit != e.netBit[b]) { return Status::Bit; }
  return Status::Pass;
}

QString passToken(const ExpPort& e, int b) {
  if (e.openNc) { return QStringLiteral("NC"); }
  if (!e.bitConst[b].isEmpty()) { return "C:" + e.bitConst[b]; }
  return "N:" + e.netName[b];
}

QString failMessage(Status st, const ExpPort& e, const ActualPort& ap,
                    int b) {
  const QString et = expectedBitText(e, b);
  const QString at = actualBitText(ap.bits.value(b));
  if (st == Status::Extra) { return "빈 자리에 연결됨: " + at; }
  if (st == Status::Missing) { return "연결 없음 — 기대 " + et; }
  if (st == Status::Bit) {
    return QString("비트 번호 다름: 기대 %1, 실제 %2").arg(et, at);
  }
  if (st == Status::Net) {
    return QString("다른 네트 연결: 기대 %1, 실제 %2").arg(et, at);
  }
  if (st == Status::Const) {
    return QString("상수 불일치: 기대 %1, 실제 %2").arg(et, at);
  }
  return QString();
}

}  // namespace cmpdetail
}  // namespace top::verify
