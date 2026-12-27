#include "parser/PortSyntax.h"
#include <QRegularExpression>

namespace bypass {
namespace {

bool simpleName(const QString& s) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_$]*$"));
  return re.match(s).hasMatch();
}

}  // namespace

QString widthRangeText(const BypassPort& port) {
  if (port.widthKnown && port.width <= 1) { return QString(); }
  if (port.widthKnown) { return QString("[%1:0]").arg(port.width - 1); }
  const QString expr = port.widthExpr.trimmed();
  if (simpleName(expr)) { return QString("[%1-1:0]").arg(expr); }
  return QString("[(%1)-1:0]").arg(expr);
}

QString portDeclText(const BypassPort& port) {
  const QString range = widthRangeText(port);
  if (range.isEmpty()) {
    return QString("%1 %2").arg(port.direction, port.signal);
  }
  return QString("%1 %2 %3").arg(port.direction, range, port.signal);
}

QString replicationCount(const BypassPort& port) {
  if (port.widthKnown) { return QString::number(port.width); }
  const QString expr = port.widthExpr.trimmed();
  if (simpleName(expr)) { return expr; }
  return QString("(%1)").arg(expr);
}

}  // namespace bypass
