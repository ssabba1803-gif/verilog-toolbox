#include "types/DemuxTypes.h"

namespace apb_demux {

QString definePrefix(const QString& algorithm) {
  return QStringLiteral("APB_") + algorithm.toUpper();
}

QString Issue::toText() const {
  QString where = file;
  if (row > 0) {
    where += QString(" %1행").arg(row);
    where += column.isEmpty() ? QString()
                              : QString(" %1열").arg(column);
  }
  return toolbox::formatError(target, where, cause, action);
}

QString Row::baseHex() const {
  return QStringLiteral("0x") +
      QString("%1").arg(base, 4, 16, QLatin1Char('0')).toUpper();
}

QString Row::endHex() const {
  return QStringLiteral("0x") +
      QString("%1").arg(end, 4, 16, QLatin1Char('0')).toUpper();
}

QString Row::rangeText() const { return baseHex() + "~" + endHex(); }

QString Row::defineText() const {
  if (algorithm.isEmpty()) { return QStringLiteral("-"); }
  return defineBase + QStringLiteral("/END");
}

QString Row::pselPort() const {
  return QStringLiteral("PSEL_") + algorithm;
}

bool Row::inRange(quint16 addr) const {
  return baseOk && endOk && base <= addr && addr <= end;
}

int DemuxResult::errorCount() const {
  int n = 0;
  for (const Issue& it : issues) {
    if (it.error) { n += 1; }
  }
  return n;
}

int DemuxResult::warningCount() const {
  int n = 0;
  for (const Issue& it : issues) {
    if (!it.error) { n += 1; }
  }
  return n;
}

int DemuxResult::slaveCount(const QString& subTop) const {
  const auto it = groups.constFind(subTop);
  return it == groups.constEnd() ? 0 : static_cast<int>(it->size());
}

QString DemuxResult::errorText() const {
  QStringList lines;
  for (const Issue& it : issues) {
    if (it.error) { lines << it.toText(); }
  }
  return lines.join(QStringLiteral("\n\n"));
}

int DemuxResult::moduleIndex(const QString& subTop) const {
  for (int i = 0; i < modules.size(); ++i) {
    if (modules.at(i).subTop == subTop) { return i; }
  }
  return -1;
}

}  // namespace apb_demux
