#include "parser/WidthQuery.h"
#include "parser/PortSyntax.h"
#include "parser/WidthEval.h"

namespace bypass {

bool numericWidth(const Design& design, const BypassPort& port,
                  qlonglong& out) {
  if (port.widthKnown) {
    out = port.width;
    return true;
  }
  const WidthValue v = evalWidthExpr(port.widthExpr, design.paramValues);
  if (!v.syntaxOk || !v.constant) { return false; }
  out = v.value;
  return true;
}

QString zeroLiteralFor(const BypassPort& port) {
  const QString count = replicationCount(port);
  if (port.widthKnown && port.width <= 1) { return QString("1'b0"); }
  if (!port.widthKnown && port.widthExpr.trimmed() == QLatin1String("1")) {
    return QString("1'b0");
  }
  return QString("{%1{1'b0}}").arg(count);
}

}  // namespace bypass
