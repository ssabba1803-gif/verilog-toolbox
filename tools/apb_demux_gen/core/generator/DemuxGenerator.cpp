#include "generator/DemuxGenerator.h"
#include "generator/DefineGen.h"
#include "generator/ModuleGen.h"

namespace apb_demux {

void generateArtifacts(DemuxResult& res) {
  res.globalDefine.clear();
  res.modules.clear();
  if (!res.ok) { return; }
  res.globalDefine = buildGlobalDefine(res);
  for (const QString& subTop : res.subTops) {
    const QVector<int> idxs = res.groups.value(subTop);
    QVector<Row> group;
    for (int idx : idxs) { group.append(res.rows.at(idx)); }
    ModuleUnit unit;
    unit.subTop = subTop;
    unit.moduleName = QStringLiteral("apb_demux_") + subTop;
    unit.fileName = moduleFileName(subTop);
    unit.verilog = buildModuleVerilog(subTop, group);
    unit.rowIndexes = idxs;
    res.modules.append(unit);
  }
}

}  // namespace apb_demux
