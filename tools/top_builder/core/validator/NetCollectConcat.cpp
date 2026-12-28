#include <QMap>
#include <QString>
#include "parser/NetSlice.h"
#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

void addConcatUses(Collected& out, QMap<QString, int>& indexByName,
                   const ModuleSource& m) {
  for (const InputRow& row : m.rows) {
    if (!row.valid || !row.isConcat) { continue; }
    if (row.direction != "input" && row.direction != "output") { continue; }
    for (const ConcatRow& c : m.concatRows) {
      if (c.port != row.signal) { continue; }
      if (c.type.toLower() == "const") { continue; }
      const NetTemplate tpl = parseNetTemplate(c.topNet + c.netBits);
      if (!tpl.ok || !tpl.sliced) { continue; }
      const int w = tpl.hi - tpl.lo + 1;
      NetUse use;
      use.moduleIndex = m.instanceId > 0 ? m.instanceId : m.index;
      use.moduleName = m.moduleName;
      use.instanceName = m.instanceName;
      use.fileName = m.fileName;
      use.excelRow = row.excelRow;
      use.subDirection = row.direction;
      use.bitDepth = QString::number(w);
      use.sliced = true;
      use.sliceHi = tpl.hi;
      use.sliceLo = tpl.lo;
      const int at = indexByName.value(tpl.base, -1);
      if (at < 0) {
        NetInfo info;
        info.name = tpl.base;
        info.topType = "wire";
        info.bitDepth = use.bitDepth;
        info.sliced = true;
        info.spanHi = tpl.hi;
        use.topType = "wire";
        info.uses.append(use);
        indexByName.insert(tpl.base, static_cast<int>(out.nets.size()));
        out.nets.append(info);
        continue;
      }
      use.topType = out.nets[at].topType;
      out.nets[at].sliced = true;
      out.nets[at].uses.append(use);
    }
  }
}

}  // namespace netdetail
}  // namespace top
