#pragma once
#include <QVector>
#include "diff/MapDiff.h"
#include "types/RtlDesign.h"

namespace apb {
namespace mapdiff {

void appendRegisters(const RtlDesign& oldD, const RtlDesign& newD,
                     QVector<DiffEntry>& out, DiffSummary& sum);

}  // namespace mapdiff
}  // namespace apb
