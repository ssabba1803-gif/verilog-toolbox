#include "generator/GenFormat.h"

namespace top {
namespace gen {

QString instanceBlock(const ModuleSource& module) {
  const QString modName = effectiveModuleName(module);
  const QString note = module.bypass ? QStringLiteral("  // bypass")
                                     : QString();
  QString out = QString("  %1 %2 (%3\n")
                    .arg(modName, module.instanceName, note);
  const int count = static_cast<int>(module.rows.size());
  for (int i = 0; i < count; ++i) {
    const InputRow& row = module.rows.at(i);
    const QString map = row.isNc ? QString() : row.topNet;
    const QString comma = (i + 1 < count) ? QString(",") : QString();
    out += QString("    .%1 (%2)%3\n").arg(row.signal, map, comma);
  }
  out += "  );\n";
  return out;
}

}  // namespace gen
}  // namespace top
