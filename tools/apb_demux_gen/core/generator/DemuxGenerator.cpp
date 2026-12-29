#include "generator/DemuxGenerator.h"
#include "generator/DefineGen.h"
#include "generator/ModuleGen.h"
#include "generator/TopGen.h"

namespace apb_demux {
namespace {

void appendZeroUniqueWarnings(DemuxResult& res) {
  for (const QString& sub : zeroUniqueSubTops(res)) {
    Issue w;
    w.error = false;
    w.column = QStringLiteral("Top");
    w.message =
        QString("경고: SubTop '%1'은 apb_demux_top에서 매칭할 고유 "
                "슬레이브가 0개입니다(ALL/다중 공통만 포함)").arg(sub);
    w.cause = QString("SubTop '%1'에 전용 슬레이브가 없어 PSEL_%1은 항상 "
                      "0입니다.").arg(sub);
    w.action = QStringLiteral("이 SubTop에 전용 주소 행을 추가하거나 "
                              "의도된 동작이면 그대로 두세요.");
    res.issues.append(w);
  }
}

}  // namespace

void generateArtifacts(DemuxResult& res) {
  res.globalDefine.clear();
  res.topVerilog.clear();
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
  res.topVerilog = buildTopVerilog(res);
  appendZeroUniqueWarnings(res);
}

}  // namespace apb_demux
