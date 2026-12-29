#include "parser/TokenRules.h"
#include <QRegularExpression>
#include "VerilogLiteral.h"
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
  // Verilog 상수 리터럴 판정은 shared/VerilogLiteral의 공통 파서가 한다.
  return toolbox::isVerilogLiteral(s);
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
