#include "diff/MapDiffInternal.h"
#include "diff/MapDiffRegs.h"

namespace apb {
namespace mapdiff {
namespace {

DiffEntry makeEntry(const QString& scope, const QString& kind,
                    const QString& name, const QString& before,
                    const QString& after, const QString& detail) {
  DiffEntry e;
  e.scope = scope;
  e.kind = kind;
  e.kindLabel = labelFor(kind);
  e.mark = markFor(kind);
  e.name = name;
  e.before = before;
  e.after = after;
  e.detail = detail;
  return e;
}

QString signalState(const SignalMap& m) {
  return whereText(m) + " · " + accessText(m) + " · Reset " + resetText(m);
}

void appendSignalAdded(const SignalMap& m, QVector<DiffEntry>& out,
                       DiffSummary& sum) {
  out.append(makeEntry(QStringLiteral("신호"), "Added", m.name, QString(),
                       signalState(m), "신호가 새로 추가되었습니다."));
  ++sum.added;
}

void appendSignalRemoved(const SignalMap& m, QVector<DiffEntry>& out,
                         DiffSummary& sum) {
  out.append(makeEntry(QStringLiteral("신호"), "Removed", m.name,
                       signalState(m), QString(),
                       "신호가 삭제되었습니다. 이 신호를 쓰던 SW를 확인하세요."));
  ++sum.removed;
}

void appendSignalChanges(const SignalMap& a, const SignalMap& b,
                         QVector<DiffEntry>& out, DiffSummary& sum) {
  if (bitsMoved(a, b)) {
    out.append(makeEntry("신호", "Moved", a.name, whereText(a), whereText(b),
                         "주소 또는 비트 위치가 바뀌었습니다."));
    ++sum.moved;
  }
  if (accessDiffers(a, b)) {
    out.append(makeEntry("신호", "Access", a.name, accessText(a),
                         accessText(b),
                         "Access(쓰기·읽기 규칙)가 바뀌었습니다."));
    ++sum.accessChanged;
  }
  if (resetDiffers(a, b)) {
    out.append(makeEntry("신호", "Reset", a.name, resetText(a), resetText(b),
                         "초기 Reset 값이 바뀌었습니다."));
    ++sum.resetChanged;
  }
  if (a.direction != b.direction) {
    out.append(makeEntry("신호", "Direction", a.name, a.direction,
                         b.direction,
                         "신호 방향(input/output/internal)이 바뀌었습니다."));
    ++sum.directionChanged;
  }
}

}  // namespace

void appendSignalEntries(const QMap<QString, SignalMap>& oldSnap,
                         const QMap<QString, SignalMap>& newSnap,
                         const RtlDesign& oldD, const RtlDesign& newD,
                         QVector<DiffEntry>& entries, DiffSummary& sum) {
  for (auto it = newSnap.constBegin(); it != newSnap.constEnd(); ++it) {
    if (!oldSnap.contains(it.key())) { appendSignalAdded(it.value(), entries,
                                                          sum); }
  }
  for (auto it = oldSnap.constBegin(); it != oldSnap.constEnd(); ++it) {
    if (!newSnap.contains(it.key())) {
      appendSignalRemoved(it.value(), entries, sum);
    }
  }
  for (auto it = oldSnap.constBegin(); it != oldSnap.constEnd(); ++it) {
    if (!newSnap.contains(it.key())) { continue; }
    appendSignalChanges(it.value(), newSnap.value(it.key()), entries, sum);
  }
  appendRegisters(oldD, newD, entries, sum);
}
}  // namespace mapdiff
}  // namespace apb
