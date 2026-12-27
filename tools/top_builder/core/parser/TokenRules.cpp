#include "parser/TokenRules.h"
#include <QRegularExpression>
#include "parser/BitDepthExpr.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace {
QString stripLeadingZeros(const QString& digits) {
  QString out = digits;
  while (out.size() > 1 && out.startsWith(QLatin1Char('0'))) {
    out.remove(0, 1);
  }
  return out;
}
}  // namespace

bool isAllDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

bool smallIntValue(const QString& digits, int maxVal, int& out) {
  if (!isAllDigits(digits) || digits.size() > 10) { return false; }
  bool ok = false;
  const qlonglong v = digits.toLongLong(&ok);
  if (!ok || v < 0 || v > maxVal) { return false; }
  out = static_cast<int>(v);
  return true;
}

bool isNcName(const QString& s) {
  return s.compare(QLatin1String("NC"), Qt::CaseInsensitive) == 0;
}

bool isConstLiteral(const QString& s) {
  // Verilog 리터럴: 크기는 0으로 시작하지 않는 10진수(0 크기는 불법),
  // 부호 s/S 선택, 밑별 자릿수만 허용(b=01, d=0-9, o=0-7, h=0-9a-f).
  // x/z/? 는 b/o/h만, 첫 자리 밑줄 불가(뒤쪽 밑줄은 허용).
  static const QRegularExpression re(QStringLiteral(
      "^(?:[1-9][0-9_]*)?'[sS]?(?:[bB][01xXzZ?][01xXzZ?_]*|"
      "[oO][0-7xXzZ?][0-7xXzZ?_]*|[dD][0-9][0-9_]*|"
      "[hH][0-9a-fA-FxXzZ?][0-9a-fA-FxXzZ?_]*)$"));
  return re.match(s).hasMatch();
}

bool isSimpleName(const QString& s) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_$]*$"));
  return re.match(s).hasMatch();
}

bool bitDepthSyntaxOk(const QString& expr) {
  return bitDepthExprOk(expr);
}

bool sameBitDepth(const QString& a, const QString& b) {
  const QString ta = a.trimmed();
  const QString tb = b.trimmed();
  if (isAllDigits(ta) && isAllDigits(tb)) {
    return stripLeadingZeros(ta) == stripLeadingZeros(tb);
  }
  return ta == tb;
}

QStringList identifiersIn(const QString& expr) {
  static const QRegularExpression re(QStringLiteral(
      "(?<![A-Za-z0-9_$])([A-Za-z_][A-Za-z0-9_$]*)"));
  QStringList out;
  auto it = re.globalMatch(expr);
  while (it.hasNext()) {
    const QString name = it.next().captured(1);
    if (isVerilogKeyword(name)) { continue; }
    if (!out.contains(name)) { out.append(name); }
  }
  return out;
}

}  // namespace top
