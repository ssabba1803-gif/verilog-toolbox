#include "generator/VerilogGenerator.h"
#include "parser/TextRules.h"

namespace bypass {
namespace {

QString effectiveParams(const Design& design) {
  if (design.rawHeader) { return design.paramText; }
  QStringList parts;
  for (const QString& name : design.parameters) {
    const qlonglong v = design.paramValues.value(name, 8);
    parts << QString("parameter %1 = %2").arg(name).arg(v);
  }
  return parts.join(QStringLiteral(",\n"));
}

int countKind(const QVector<Rule>& rules, Rule::Kind kind) {
  int n = 0;
  for (const Rule& r : rules) {
    if (r.kind == kind) { ++n; }
  }
  return n;
}

QString headerBlock(const Design& design, const QVector<Rule>& rules) {
  const QString rule = "// " + QString(66, QLatin1Char('-')) + "\n";
  QString out = rule;
  out += "// Verilog Toolbox - Bypass Module Builder (Verilog-2001)\n";
  out += QString("// Source module: %1\n").arg(design.moduleName);
  out += QString("// Bypass module: %1_bypass\n").arg(design.moduleName);
  out += QString("// Rules: direct %1, PREADY=1 %2, zero %3, constant %4\n")
             .arg(countKind(rules, Rule::Direct))
             .arg(countKind(rules, Rule::PreadyOne))
             .arg(countKind(rules, Rule::Zero))
             .arg(countKind(rules, Rule::Constant));
  out += rule;
  return out;
}

}  // namespace

QString generateBypassCode(const Design& design,
                           const QVector<Rule>& rules) {
  const QString params = effectiveParams(design);
  const QString ports = indentBlock(design.portText, "  ");
  QString out = headerBlock(design, rules);
  const QString modName = design.moduleName + "_bypass";
  if (params.trimmed().isEmpty()) {
    out += QString("module %1 (\n%2\n);\n").arg(modName, ports);
  } else {
    out += QString("module %1 #(\n%2\n) (\n%3\n);\n")
               .arg(modName, indentBlock(params, "  "), ports);
  }
  out += "\n";
  for (const Rule& r : rules) { out += "  " + r.assignText + "\n"; }
  out += "\nendmodule\n";
  return out;
}

}  // namespace bypass
