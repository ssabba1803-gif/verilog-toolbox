#include "parser/ConstantRules.h"
#include <QRegularExpression>
#include "parser/ConstantInternal.h"

namespace bypass {
namespace {

bool hasCStylePrefix(const QString& t) {
  if (t.size() < 2 || t.at(0) != QLatin1Char('0')) { return false; }
  const QChar c = t.at(1).toLower();
  return c == QLatin1Char('x') || c == QLatin1Char('b');
}

QString wideLiteral(const ConstValue& c, int width, const QString& t) {
  if (c.hasSize && c.size == width && !c.cStyle) { return t; }
  const QString hex = QString::number(c.value, 16).toUpper();
  return QString("%1'h%2").arg(width).arg(hex);
}

}  // namespace

ConstValue parseConstant(const QString& text) {
  const QString t = text.trimmed();
  if (t.isEmpty()) { return ConstValue(); }
  static const QRegularExpression dec(QStringLiteral("^[0-9][0-9_]*$"));
  if (dec.match(t).hasMatch()) { return cdetail::parseDecimal(t); }
  const ConstValue c = hasCStylePrefix(t) ? cdetail::parseCStyle(t)
                                          : ConstValue();
  if (c.ok || !c.cause.isEmpty()) { return c; }
  const ConstValue v = cdetail::parseVerilogLiteral(t);
  if (v.ok || !v.cause.isEmpty()) { return v; }
  if (t.contains(QLatin1Char('\''))) {
    return cdetail::bad(
        QString("상수 '%1'의 형식이 올바르지 않습니다.").arg(t),
        "8'hA5, 4'b1010, 8'd255, 4'o17처럼 적으세요(x/z 값은 쓰지 않습니다).");
  }
  return cdetail::bad(QString("상수 '%1'의 형식이 올바르지 않습니다.").arg(t),
      "0, 1, 42, 0xFF, 8'hA5, 4'b1010처럼 적으세요.");
}

QString formatConstant(const ConstValue& c, int width,
                       const QString& original) {
  const QString t = original.trimmed();
  if (width == 1) { return c.value != 0 ? QString("1'b1") : QString("1'b0"); }
  if (width > 1) { return wideLiteral(c, width, t); }
  if (t.startsWith("0x", Qt::CaseInsensitive) ||
      t.startsWith("0b", Qt::CaseInsensitive)) {
    const QString hex = QString::number(c.value, 16).toUpper();
    return QString("%1'h%2").arg(c.size).arg(hex);
  }
  return t;
}

}  // namespace bypass
