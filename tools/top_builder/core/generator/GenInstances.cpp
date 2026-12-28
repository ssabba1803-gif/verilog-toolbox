#include "generator/GenFormat.h"

namespace top {
namespace gen {

QString instanceBlock(const ModuleSource& module) {
  QString out = QString("  %1 %2 (\n")
                    .arg(module.moduleName, module.instanceName);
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
