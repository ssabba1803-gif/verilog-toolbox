#include "diff/MapDiffRegs.h"
#include "diff/MapDiffInternal.h"

namespace apb {
namespace mapdiff {

void appendRegisters(const RtlDesign& oldD, const RtlDesign& newD,
                     QVector<DiffEntry>& out, DiffSummary& sum) {
  for (int a = 0; a < kAddressCount; ++a) {
    const bool was = oldD.bytes.at(a).used;
    const bool now = newD.bytes.at(a).used;
    if (was == now) { continue; }
    DiffEntry e;
    e.scope = QStringLiteral("레지스터");
    e.kind = now ? "Added" : "Removed";
    e.kindLabel = labelFor(e.kind);
    e.mark = markFor(e.kind);
    e.name = QString("I2C %1").arg(a);
    const QString where = QString("PADDR 0x%1")
        .arg(a / kLanes * kLanes, 3, 16, QLatin1Char('0')).toUpper();
    if (now) {
      e.after = where;
      e.detail = "레지스터(주소 행)가 새로 추가되었습니다.";
      ++sum.added;
    } else {
      e.before = where;
      e.detail = "레지스터(주소 행)가 삭제되었습니다.";
      ++sum.removed;
    }
    out.append(e);
  }
}

}  // namespace mapdiff
}  // namespace apb
