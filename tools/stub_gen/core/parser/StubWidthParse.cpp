#include <QStringList>
#include "parser/StubText.h"
#include "parser/StubWidth.h"

namespace stub {
namespace {

bool isAtomExpr(const QString& e) {
  if (e.isEmpty()) { return false; }
  if (e.startsWith(QLatin1Char('`'))) { return isIdent(e.mid(1)); }
  return isIdent(e) || e.at(0).isDigit();
}

QString noSpaces(const QString& s) {
  QString t = s;
  t.remove(QLatin1Char(' '));
  return t;
}

// 한 차원 "[a:b]"의 폭(bits) 또는 기호식(expr)을 계산한다.
bool eatDim(const QString& inner, const QHash<QString, int>& params,
            int& bits, QString& expr) {
  const QStringList parts = splitTopLevel(inner, QLatin1Char(':'));
  if (parts.size() != 2) { return false; }
  const QString msb = squeeze(parts.at(0));
  const QString lsb = squeeze(parts.at(1));
  int a = 0;
  int b = 0;
  const bool okM = evalConst(msb, params, a);
  const bool okL = evalConst(lsb, params, b);
  if (okM && okL) {
    bits = qMax(1, a >= b ? a - b + 1 : b - a + 1);
    expr = QString::number(bits);
    return true;
  }
  const QString m = noSpaces(msb);
  const bool minusOne = m.endsWith(QStringLiteral("-1"));
  const QString base = minusOne ? m.left(m.size() - 2) : QString();
  if (lsb == QLatin1String("0") && isAtomExpr(base)) {
    bits = 0;
    expr = base;
    return true;
  }
  if (msb == QLatin1String("0") && isAtomExpr(lsb)) {
    bits = 0;
    expr = lsb + QStringLiteral("+1");
    return true;
  }
  if (lsb == QLatin1String("0") && isAtomExpr(msb)) {
    bits = 0;
    expr = msb + QStringLiteral("+1");
    return true;
  }
  if (msb.isEmpty() || lsb.isEmpty()) { return false; }
  bits = 0;
  expr = QStringLiteral("(%1)-(%2)+1").arg(msb, lsb);
  return true;
}

}  // namespace

void resolveRange(const QString& range, const QHash<QString, int>& params,
                  Port& p) {
  p.range = squeeze(range);
  p.widthBits = 1;
  p.widthExpr = QStringLiteral("1");
  if (p.range.isEmpty()) { return; }
  if (!p.range.startsWith(QLatin1Char('['))) { return; }
  QStringList exprs;
  long long total = 1;
  bool allKnown = true;
  bool any = false;
  int pos = 0;
  while (pos < p.range.size() && p.range.at(pos) == QLatin1Char('[')) {
    const int close = p.range.indexOf(QLatin1Char(']'), pos);
    if (close < 0) { break; }
    const QString inner = p.range.mid(pos + 1, close - pos - 1);
    int bits = 0;
    QString expr;
    if (!eatDim(inner, params, bits, expr)) {
      p.widthBits = 0;
      p.widthExpr.clear();
      return;
    }
    any = true;
    if (bits > 0) {
      total *= bits;
    } else {
      allKnown = false;
    }
    exprs << expr;
    pos = close + 1;
    while (pos < p.range.size() && p.range.at(pos) == QLatin1Char(' ')) {
      pos += 1;
    }
  }
  if (!any) {
    p.widthBits = 0;
    p.widthExpr.clear();
    return;
  }
  if (allKnown && total > 0 && total <= 1000000) {
    p.widthBits = static_cast<int>(total);
    p.widthExpr = QString::number(p.widthBits);
    return;
  }
  p.widthBits = 0;
  p.widthExpr = exprs.join(QLatin1Char('*'));
}

QString zeroLiteral(const Port& p) {
  if (p.widthBits == 1) { return QStringLiteral("1'b0"); }
  if (p.widthBits > 1) {
    return QStringLiteral("{%1{1'b0}}").arg(p.widthBits);
  }
  if (p.widthExpr.isEmpty()) { return QStringLiteral("1'b0"); }
  if (isAtomExpr(p.widthExpr)) {
    return QStringLiteral("{%1{1'b0}}").arg(p.widthExpr);
  }
  return QStringLiteral("{(%1){1'b0}}").arg(p.widthExpr);
}

QString oneLiteral(const Port& p) {
  if (p.widthBits == 1) { return QStringLiteral("1'b1"); }
  if (p.widthBits > 1) {
    return QStringLiteral("{{%1{1'b0}}, 1'b1}").arg(p.widthBits - 1);
  }
  if (p.widthExpr.isEmpty()) { return QStringLiteral("1'b1"); }
  if (isAtomExpr(p.widthExpr)) {
    return QStringLiteral("{{(%1-1){1'b0}}, 1'b1}").arg(p.widthExpr);
  }
  return QStringLiteral("{{((%1)-1){1'b0}}, 1'b1}").arg(p.widthExpr);
}

}  // namespace stub
