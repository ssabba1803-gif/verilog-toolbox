#include "verify/CompareShared.h"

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
