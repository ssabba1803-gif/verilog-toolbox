#include "verify/VerifyStub.h"
#include "generator/GenFormat.h"
#include "parser/TokenRules.h"

namespace top::verify {
namespace stubdetail {

QStringList usedParams(const ModuleSource& module,
                       const QStringList& params) {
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
                          ? QStringLiteral("input") : QStringLiteral("output");
  if (range.isEmpty()) {
    return QString("  %1 wire %2").arg(dir, row.signal);
  }
  return QString("  %1 wire %2 %3").arg(dir, range, row.signal);
}

}  // namespace stubdetail

QString verifyStubText(const ModuleSource& module,
                       const QStringList& params) {
  QStringList ports;
  for (const InputRow& row : module.rows) {
    if (row.signal.isEmpty()) { continue; }
    ports << stubdetail::portLine(row);
  }
  const QString block = stubdetail::paramBlock(
      stubdetail::usedParams(module, params));
  QString out = "// L1 verification black-box stub (ports only)\n";
  out += "module " + module.moduleName + block + " (\n";
  if (!ports.isEmpty()) { out += ports.join(",\n") + "\n"; }
  out += ");\nendmodule\n";
  return out;
}

QMap<QString, QString> buildVerifyStubs(
    const QVector<ModuleSource>& modules, const QStringList& params) {
  QMap<QString, QString> out;
  for (const ModuleSource& m : modules) {
    if (out.contains(m.moduleName)) { continue; }
    out.insert(m.moduleName, verifyStubText(m, params));
  }
  return out;
}

}  // namespace top::verify
