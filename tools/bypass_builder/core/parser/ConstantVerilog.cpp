#include "parser/ConstantInternal.h"
#include <QRegularExpression>

namespace bypass {
namespace cdetail {
namespace {

ConstValue sizedValue(const QString& text, unsigned long long value,
                      int size) {
  ConstValue c;
  c.value = value;
  c.hasSize = true;
  c.size = size;
  if (size < 1 || size > 1024) {
    return bad(QString("상수 '%1'의 비트 폭 %2이(가) 범위(1~1024) 밖입니다.")
                   .arg(text).arg(size),
               "상수 비트 폭을 출력 포트 폭 이하로 적으세요.");
  }
  if (!fitsSize(value, size)) {
    return bad(QString("상수 '%1'의 값이 선언한 %2비트를 넘습니다.")
                   .arg(text).arg(size),
               "값이 맞게 비트 폭을 키우거나 더 작은 상수를 적으세요.");
  }
  c.ok = true;
  return c;
}

}  // namespace

ConstValue parseVerilogLiteral(const QString& t) {
  static const QRegularExpression re(QStringLiteral(
      "^([1-9][0-9]*)?'[sS]?([bBoOdDhH])([0-9a-fA-F_]+)$"));
  const QRegularExpressionMatch m = re.match(t);
  if (!m.hasMatch()) { return ConstValue(); }
  const QString baseCh = m.captured(2).toLower();
  int base = 10;
  if (baseCh == "b") { base = 2; }
  if (baseCh == "o") { base = 8; }
  if (baseCh == "h") { base = 16; }
  static const QRegularExpression okB(QStringLiteral("^[01_]+$"));
  static const QRegularExpression okO(QStringLiteral("^[0-7_]+$"));
  static const QRegularExpression okD(QStringLiteral("^[0-9_]+$"));
  static const QRegularExpression okH(QStringLiteral("^[0-9a-fA-F_]+$"));
  const QRegularExpression& okRe = base == 2 ? okB : base == 8 ? okO
      : base == 10 ? okD : okH;
  QString digits = m.captured(3);
  if (!okRe.match(digits).hasMatch()) {
    return bad(QString("상수 '%1'에 진수에 맞지 않는 숫자가 있습니다.").arg(t),
               "b는 0/1, o는 0~7, d는 0~9, h는 0~9/A~F만 쓰세요.");
  }
  digits.remove('_');
  bool ok = false;
  const unsigned long long value = digits.toULongLong(&ok, base);
  if (!ok) { return tooBig(t); }
  if (m.captured(1).isEmpty()) {
    ConstValue c;
    c.value = value;
    c.ok = true;
    return c;
  }
  return sizedValue(t, value, m.captured(1).toInt());
}

}  // namespace cdetail
}  // namespace bypass
