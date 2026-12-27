#include "generator/GenFormat.h"

namespace top {
namespace gen {

QString headerComment(const QString& topName,
                      const QVector<ModuleSource>& modules,
                      const QStringList& params) {
  QStringList sources;
  QStringList mods;
  for (const ModuleSource& m : modules) {
    if (!sources.contains(m.fileName)) { sources << m.fileName; }
    mods << QString("%1 (%2)").arg(effectiveModuleName(m), m.instanceName);
  }
  const QString paramText = params.isEmpty() ? QString("(none)")
                                             : params.join(", ");
  const QString rule = "// " + QString(70, QLatin1Char('-')) + "\n";
  QString out;
  out += rule;
  out += "// Verilog Toolbox - Top Builder (Verilog-2001)\n";
  out += QString("// Top module: %1\n").arg(topName);
  out += QString("// Parameters used: %1\n").arg(paramText);
  out += QString("// Source files: %1\n").arg(sources.join(", "));
  out += QString("// Modules: %1\n").arg(mods.join(", "));
  out += rule;
  return out;
}

}  // namespace gen
}  // namespace top
