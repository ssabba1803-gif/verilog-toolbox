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
      const QString key = row.netBase.isEmpty() ? row.topNet : row.netBase;
      NetUse use;
      use.moduleIndex = m.instanceId > 0 ? m.instanceId : m.index;
      use.moduleName = m.moduleName;
      use.instanceName = m.instanceName;
      use.fileName = m.fileName;
      use.excelRow = row.excelRow;
      use.subDirection = row.direction;
      use.topType = row.topType;
      use.bitDepth = row.bitDepth;
      use.sliced = row.sliced;
      use.sliceHi = row.sliceHi;
      use.sliceLo = row.sliceLo;
      use.logic = !row.checkNote.trimmed().isEmpty();
      const int at = indexByName.value(key, -1);
      if (at < 0) {
        NetInfo info;
        info.name = key;
        info.topType = row.topType;
        info.bitDepth = row.bitDepth;
        info.sliced = row.sliced;
        info.hasLogic = use.logic;
        info.uses.append(use);
        indexByName.insert(key, static_cast<int>(out.nets.size()));
        out.nets.append(info);
        continue;
      }
      if (row.sliced) { out.nets[at].sliced = true; }
      if (use.logic) { out.nets[at].hasLogic = true; }
      out.nets[at].uses.append(use);
    }
  }
  for (const ModuleSource& m : modules) {
    addConcatUses(out, indexByName, m);
  }
  return out;
}

}  // namespace netdetail
}  // namespace top
