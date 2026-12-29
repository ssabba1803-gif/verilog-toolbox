#include "sim/TbGen.h"
#include <QSet>
#include <algorithm>
#include "sim/TbInternal.h"

namespace apb_demux {
namespace {

bool mappedAt(const QVector<Row>& rows, quint16 addr) {
  for (const Row& r : rows) {
    if (r.inRange(addr)) { return true; }
  }
  return false;
}

void addIfUnmapped(const QVector<Row>& rows, QSet<int>& seen,
                   QVector<quint16>& out, int value) {
  if (value < 0 || value > 0xFFFF) { return; }
  const quint16 addr = static_cast<quint16>(value);
  if (mappedAt(rows, addr) || seen.contains(addr)) { return; }
  seen.insert(addr);
  out.append(addr);
}

}  // namespace

QString testbenchFileName(const QString& subTop) {
  return QStringLiteral("tb_apb_demux_") + subTop + QStringLiteral(".v");
}

QVector<quint16> collectUnmappedAddresses(const QVector<Row>& groupRows) {
  QSet<int> seen;
  QVector<quint16> out;
  for (const Row& r : groupRows) {
    if (!r.baseOk || !r.endOk || r.base > r.end) { continue; }
    addIfUnmapped(groupRows, seen, out, static_cast<int>(r.base) - 1);
    addIfUnmapped(groupRows, seen, out, static_cast<int>(r.end) + 1);
  }
  addIfUnmapped(groupRows, seen, out, 0);
  addIfUnmapped(groupRows, seen, out, 0xFFFF);
  std::sort(out.begin(), out.end());
  return out;
}

QString buildTestbench(const ModuleUnit& unit, const QVector<Row>& rows) {
  QStringList out;
  out << QString("module tb_apb_demux_%1;").arg(unit.subTop);
  out << QString();
  tbd::appendDecls(out, unit, rows);
  tbd::appendTasks(out, rows);
  const QVector<quint16> unmapped = collectUnmappedAddresses(rows);
  tbd::appendInit(out, rows, unmapped);
  out << QStringLiteral("endmodule");
  out << QString();
  return out.join(QLatin1Char('\n'));
}

}  // namespace apb_demux
