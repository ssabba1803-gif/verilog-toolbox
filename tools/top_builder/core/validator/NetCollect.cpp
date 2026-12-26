#include <QMap>
#include "parser/TokenRules.h"
#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

Collected collectNets(const QVector<ModuleSource>& modules) {
  Collected out;
  QMap<QString, int> indexByName;
  for (const ModuleSource& m : modules) {
    for (const InputRow& row : m.rows) {
      if (!row.valid) { continue; }
      for (const QString& p : identifiersIn(row.bitDepth)) {
        if (!out.params.contains(p)) { out.params.append(p); }
      }
      if (!row.isNet) { continue; }
      NetUse use;
      use.moduleIndex = m.index;
      use.moduleName = m.moduleName;
      use.fileName = m.fileName;
      use.excelRow = row.excelRow;
      use.subDirection = row.direction;
      use.topType = row.topType;
      use.bitDepth = row.bitDepth;
      const int at = indexByName.value(row.topNet, -1);
      if (at < 0) {
        NetInfo info;
        info.name = row.topNet;
        info.topType = row.topType;
        info.bitDepth = row.bitDepth;
        info.uses.append(use);
        indexByName.insert(row.topNet, static_cast<int>(out.nets.size()));
        out.nets.append(info);
        continue;
      }
      out.nets[at].uses.append(use);
    }
  }
  return out;
}

}  // namespace netdetail
}  // namespace top
