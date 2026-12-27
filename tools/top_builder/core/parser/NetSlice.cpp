#include "parser/NetSlice.h"
#include "parser/NetSliceInternal.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace {

// 대괄호 안 비트 하나(예: "0")를 읽어 슬라이스로 표시한다.
NetTemplate parseSingle(NetTemplate t, const QString& text,
                        const QString& inside) {
  int v = 0;
  NetTemplate r = slicedetail::parseIndex(t, text, inside, v);
  if (!r.ok) { return r; }
  r.sliced = true;
  r.hi = v;
  r.lo = v;
  return r;
}

// 대괄호 안(예: "15:8")을 읽어 hi/lo와 sliced를 채운다.
NetTemplate parseInside(NetTemplate t, const QString& text,
                        const QString& inside) {
  using slicedetail::badSlice;
  using slicedetail::parseIndex;
  const int colon = inside.indexOf(':');
  if (colon < 0) { return parseSingle(t, text, inside); }
  const QString left = inside.left(colon);
  const QString right = inside.mid(colon + 1);
  if (right.isEmpty() || right.contains(':')) { return badSlice(t, text); }
  int hi = 0;
  int lo = 0;
  NetTemplate r = parseIndex(t, text, left, hi);
  if (!r.ok) { return r; }
  r = parseIndex(t, text, right, lo);
  if (!r.ok) { return r; }
  if (hi < lo) {
    return slicedetail::fail(t,
        QString("Top Net Name '%1'의 비트 범위가 역순입니다(MSB < LSB).")
            .arg(text),
        "bus[7:0]처럼 MSB(큰 수)를 왼쪽에, LSB(작은 수)를 오른쪽에 "
        "적으세요.");
  }
  t.sliced = true;
  t.hi = hi;
  t.lo = lo;
  return t;
}

// 기본 이름의 {i} 플레이스홀더와 식별자 모양을 검사한다.
NetTemplate finishTemplate(NetTemplate t, const QString& text,
                           const QString& base) {
  t.base = base;
  QString probe = base;
  if (probe.contains(QStringLiteral("{i}"))) {
    t.hasIndexPlaceholder = true;
    probe.replace(QStringLiteral("{i}"), QStringLiteral("0"));
  }
  if (probe.contains('{') || probe.contains('}')) {
    return slicedetail::fail(t,
        QString("Top Net Name '%1'의 플레이스홀더가 올바르지 않습니다.")
            .arg(text),
        "인스턴스 번호 자리에는 {i}만 쓸 수 있습니다(예: data_{i}).");
  }
  if (!isVerilogIdentifier(probe)) {
    return slicedetail::badName(t, text);
  }
  return t;
}

}  // namespace

NetTemplate parseNetTemplate(const QString& text) {
  const int open = text.indexOf('[');
  if (open < 0) { return finishTemplate(NetTemplate(), text, text); }
  const bool badClose = !text.endsWith(']') ||
      text.indexOf('[', open + 1) >= 0 ||
      text.indexOf(']') != text.size() - 1;
  if (badClose) { return slicedetail::badSlice(NetTemplate(), text); }
  const QString inside = text.mid(open + 1, text.size() - open - 2);
  if (inside.isEmpty()) { return slicedetail::badSlice(NetTemplate(), text); }
  NetTemplate t = parseInside(NetTemplate(), text, inside);
  if (!t.ok) { return t; }
  return finishTemplate(t, text, text.left(open));
}

}  // namespace top
