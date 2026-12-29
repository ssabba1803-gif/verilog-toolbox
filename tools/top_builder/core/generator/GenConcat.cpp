#include "generator/GenConcat.h"
#include <QSet>
#include "generator/GenFormat.h"

namespace top {
namespace gen {
namespace {

struct AssignPair {
  QString lhs;
  QString rhs;
};

QString rowKey(const ModuleSource& m, int excelRow) {
  return m.instanceName + "#" + QString::number(excelRow);
}

QString uniqueWire(const QString& base, QSet<QString>& used) {
  QString cand = base;
  int n = 1;
  while (used.contains(cand)) {
    cand = base + "_" + QString::number(n);
    ++n;
  }
  used.insert(cand);
  return cand;
}

QString rhsOf(const ConcatRow& c) {
  if (c.type.toLower() == "const") { return c.topNet; }
  return c.topNet + c.netBits;
}

void appendAssigns(const QVector<AssignPair>& pairs, QStringList& out) {
  int maxLhs = 0;
  for (const AssignPair& p : pairs) {
    maxLhs = qMax(maxLhs, static_cast<int>(p.lhs.size()));
  }
  for (const AssignPair& p : pairs) {
    const QString pad(maxLhs - p.lhs.size() + 1, QLatin1Char(' '));
    out << QString("  assign %1%2= %3;").arg(p.lhs, pad, p.rhs);
  }
}

void planOne(const ModuleSource& m, const InputRow& row,
             QHash<QString, QString>& wireByRow, QStringList& wireLines,
             QVector<CatWireDecl>& wireItems, QStringList& assignLines,
             QSet<QString>& used) {
  for (const ConcatRow& c : m.concatRows) {
    if (c.port != row.signal) { continue; }
    if (concatRowUndecomposable(c)) { return; }
  }
  const QString base = m.instanceName + "_" + row.signal + "_cat";
  const QString name = uniqueWire(base, used);
  wireLines << wireDecl(row.bitDepth, name);
  wireItems.append(CatWireDecl{row.bitDepth, name});
  wireByRow.insert(rowKey(m, row.excelRow), name);
  QVector<AssignPair> pairs;
  for (const ConcatRow& c : m.concatRows) {
    if (c.port != row.signal) { continue; }
    const QString cat = name + c.portBits;
    if (row.direction == "output") {
      pairs.append({c.topNet + c.netBits, cat});
      continue;
    }
    pairs.append({cat, rhsOf(c)});
  }
  appendAssigns(pairs, assignLines);
}

}  // namespace

ConcatOutput planConcat(const QVector<ModuleSource>& modules,
                        const QVector<NetInfo>& nets) {
  ConcatOutput out;
  QSet<QString> used;
  for (const NetInfo& n : nets) { used.insert(n.name); }
  for (const ModuleSource& m : modules) { used.insert(m.instanceName); }
  for (const ModuleSource& m : modules) {
    for (const InputRow& row : m.rows) {
      if (!row.isConcat) { continue; }
      planOne(m, row, out.wireByRow, out.wireLines, out.wireItems,
              out.assignLines, used);
    }
  }
  return out;
}

}  // namespace gen
}  // namespace top
