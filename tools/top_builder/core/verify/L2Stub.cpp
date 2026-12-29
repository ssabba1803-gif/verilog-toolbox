#include "verify/L2Verify.h"
#include "generator/GenFormat.h"
#include "parser/TokenRules.h"

namespace top::verify {
namespace l2stub {

QStringList usedParams(const ModuleSource& module, const QStringList& params) {
  QStringList out;
  for (const QString& p : params) {
    for (const InputRow& row : module.rows) {
      if (!identifiersIn(row.bitDepth).contains(p)) { continue; }
      out << p;
      break;
    }
  }
  return out;
}

QString paramBlock(const QStringList& names) {
  if (names.isEmpty()) { return QString(); }
  QStringList parts;
  for (const QString& n : names) {
    parts << QStringLiteral("parameter %1 = 8").arg(n);
  }
  return QString(" #(%1)").arg(parts.join(", "));
}

QString portLine(const InputRow& row) {
  const QString range = gen::widthRange(row.bitDepth);
  const QString dir = row.direction == QLatin1String("input")
                          ? QStringLiteral("input wire")
                          : QStringLiteral("output reg");
  if (range.isEmpty()) { return QString("  %1 %2").arg(dir, row.signal); }
  return QString("  %1 %2 %3").arg(dir, range, row.signal);
}

}  // namespace l2stub

QString l2StubText(const ModuleSource& module, const QStringList& params) {
  QStringList ports;
  for (const InputRow& row : module.rows) {
    if (row.signal.isEmpty()) { continue; }
    ports << l2stub::portLine(row);
  }
  const QString block = l2stub::paramBlock(
      l2stub::usedParams(module, params));
  QString out = "// L2 verification stub: outputs are reg (driven by TB)\n";
  out += "module " + module.moduleName + block + " (\n";
  if (!ports.isEmpty()) { out += ports.join(",\n") + "\n"; }
  out += ");\nendmodule\n";
  return out;
}

QMap<QString, QString> buildL2Stubs(
    const QVector<ModuleSource>& modules, const QStringList& params) {
  QMap<QString, QString> out;
  for (const ModuleSource& m : modules) {
    if (out.contains(m.moduleName)) { continue; }
    out.insert(m.moduleName, l2StubText(m, params));
  }
  return out;
}

}  // namespace top::verify
