#include "parser/ConstantInternal.h"
#include <QRegularExpression>

namespace bypass {
namespace cdetail {

ConstValue bad(const QString& cause, const QString& action) {
  ConstValue c;
  c.cause = cause;
  c.action = action;
  return c;
}

ConstValue tooBig(const QString& text) {
  return bad(QString("상수 '%1' 값이 너무 큽니다.").arg(text),
             "64비트 안의 상수로 줄여서 적으세요.");
}

ConstValue parseDecimal(const QString& t) {
  QString digits = t;
  digits.remove('_');
  if (digits.size() > 20) { return tooBig(t); }
  ConstValue c;
  bool ok = false;
  c.value = digits.toULongLong(&ok, 10);
  if (!ok) { return tooBig(t); }
  c.ok = true;
  return c;
}

ConstValue parseCStyle(const QString& t) {
  static const QRegularExpression rex(
      QStringLiteral("^0[xX]([0-9a-fA-F_]+)$"));
  static const QRegularExpression reb(QStringLiteral("^0[bB]([01_]+)$"));
  const bool hex = rex.match(t).hasMatch();
  if (!hex && !reb.match(t).hasMatch()) { return ConstValue(); }
  QString digits = hex ? rex.match(t).captured(1)
                       : reb.match(t).captured(1);
  digits.remove('_');
  ConstValue c;
  bool ok = false;
  c.value = digits.toULongLong(&ok, hex ? 16 : 2);
  if (!ok) { return tooBig(t); }
  c.hasSize = true;
  c.cStyle = true;
  c.size = hex ? static_cast<int>(digits.size()) * 4
               : static_cast<int>(digits.size());
  c.ok = true;
  return c;
}

}  // namespace cdetail
}  // namespace bypass
