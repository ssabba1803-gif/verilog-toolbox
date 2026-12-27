#pragma once
#include <QMap>
#include <QString>
#include <QVector>
#include "diff/MapDiff.h"
#include "types/Access.h"
#include "types/RtlDesign.h"
#include "types/ValidationError.h"

namespace apb {
namespace mapdiff {

struct BitLoc {
  int addr = -1;
  int regBit = -1;
};

// signal 이름 → sigBit → 위치(주소, 레지스터 비트)
struct SignalMap {
  QString name;
  QString direction;
  QMap<int, BitLoc> bits;
  QMap<int, int> resets;   // addr → byte reset
  QMap<int, Access> access;
};

QMap<QString, SignalMap> snapshot(const RtlDesign& design);
void appendSignalEntries(const QMap<QString, SignalMap>& oldSnap,
                         const QMap<QString, SignalMap>& newSnap,
                         const RtlDesign& oldD, const RtlDesign& newD,
                         QVector<DiffEntry>& entries, DiffSummary& sum);
QString whereText(const SignalMap& s);
QString accessText(const SignalMap& s);
QString resetText(const SignalMap& s);
bool bitsMoved(const SignalMap& a, const SignalMap& b);
bool accessDiffers(const SignalMap& a, const SignalMap& b);
bool resetDiffers(const SignalMap& a, const SignalMap& b);
QString labelFor(const QString& kind);
QString markFor(const QString& kind);
void finishHeaderImpact(const RtlDesign& oldD, const RtlDesign& newD,
                        const QString& moduleName, QVector<DiffEntry>& entries,
                        DiffSummary& sum);
QString validationErrorText(const QVector<ValidationError>& errors,
                            const QString& fileName);

}  // namespace mapdiff
}  // namespace apb
