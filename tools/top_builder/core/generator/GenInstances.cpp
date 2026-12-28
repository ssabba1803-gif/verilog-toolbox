#include "generator/GenFormat.h"

namespace top {
namespace gen {

QString instanceBlock(const ModuleSource& module,
                      const QHash<QString, QString>& catWires) {
  QString out = QString("  %1 %2 (\n")
                    .arg(module.moduleName, module.instanceName);
  const int count = static_cast<int>(module.rows.size());
  for (int i = 0; i < count; ++i) {
    const InputRow& row = module.rows.at(i);
    QString map = row.isNc ? QString() : row.topNet;
    if (row.isConcat && !row.isNc) {
      const QString key = module.instanceName + "#" +
          QString::number(row.excelRow);
      map = catWires.value(key, row.topNet);
    }
    const QString comma = (i + 1 < count) ? QString(",") : QString();
    out += QString("    .%1 (%2)%3\n").arg(row.signal, map, comma);
  }
  out += "  );\n";
  return out;
}

}  // namespace gen
}  // namespace top
