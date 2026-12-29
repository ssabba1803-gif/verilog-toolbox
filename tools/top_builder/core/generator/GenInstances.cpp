#include <QStringList>
#include "generator/GenAlign.h"
#include "generator/GenFormat.h"

namespace top {
namespace gen {
namespace {

QString offNetText(const InputRow& row,
                   const QHash<QString, QString>& catWires,
                   const QString& instName) {
  if (row.isBaseAbsent) { return QString(); }
  if (row.isNc) { return QStringLiteral("/*NC*/"); }
  if (row.isConcat) {
    const QString key = instName + "#" + QString::number(row.excelRow);
    return catWires.value(key, row.topNet);
  }
  return row.topNet;
}

QString onNetText(const InputRow& row, const QString& off) {
  if (row.cond.onKind == 0) { return off; }
  if (row.cond.onKind == 1) { return QStringLiteral("/*NC*/"); }
  if (row.cond.onKind == 2) { return QString(); }
  return row.cond.onNet.trimmed();
}

}  // namespace

QString instanceBlock(const ModuleSource& module,
                      const QHash<QString, QString>& catWires,
                      const QHash<QString, QString>& netComments,
                      QString& error) {
  error.clear();
  const int count = static_cast<int>(module.rows.size());
  QVector<QString> offs(count);
  QVector<QString> ons(count);
  QVector<bool> offP(count, false);
  QVector<bool> onP(count, false);
  QVector<bool> uncond(count, false);
  int portW = 0;
  int netW = 0;
  int uncondCount = 0;
  for (int i = 0; i < count; ++i) {
    const InputRow& row = module.rows.at(i);
    offP[i] = !row.isBaseAbsent;
    offs[i] = offNetText(row, catWires, module.instanceName);
    onP[i] = row.cond.onKind == 0 ? offP[i] : (row.cond.onKind != 2);
    ons[i] = onNetText(row, offs[i]);
    portW = qMax(portW, static_cast<int>(row.signal.size()) + 1);
    if (offP[i]) { netW = qMax(netW, static_cast<int>(offs[i].size()) + 2); }
    if (onP[i]) { netW = qMax(netW, static_cast<int>(ons[i].size()) + 2); }
    uncond[i] = offP[i] && onP[i] && offs[i] == ons[i];
    if (uncond[i]) { ++uncondCount; }
  }
  if (uncondCount == 0 && count > 0) {
    error = QString("모듈 %1의 연결이 모두 조건부입니다 — 조건 없는 연결을 "
                    "하나 이상 두세요.").arg(module.moduleName);
    return QString();
  }
  QVector<OutLine> lines;
  auto addConn = [&](const QString& prefix, const InputRow& row,
                     const QString& netText, bool comma) {
    OutLine ln;
    ln.code = prefix + padRight("." + row.signal, portW) + " " +
              padRight("(" + netText + ")", netW) + (comma ? "," : "");
    ln.comment = commentForNet(netText, netComments);
    lines.append(ln);
  };
  int seen = 0;
  for (int i = 0; i < count; ++i) {
    if (!uncond[i]) { continue; }
    ++seen;
    addConn("    ", module.rows.at(i), offs[i], seen < uncondCount);
  }
  for (int i = 0; i < count; ++i) {
    if (uncond[i]) { continue; }
    const InputRow& row = module.rows.at(i);
    if (!offP[i] && !onP[i]) { continue; }
    if (offP[i] && onP[i]) {
      lines.append(OutLine{"`ifdef " + row.cond.macro, "", true});
      addConn("  , ", row, ons[i], false);
      lines.append(OutLine{"`else", "", true});
      addConn("  , ", row, offs[i], false);
      lines.append(OutLine{"`endif", "", true});
      continue;
    }
    const QString dir = offP[i] ? "`ifndef " : "`ifdef ";
    lines.append(OutLine{dir + row.cond.macro, "", true});
    addConn("  , ", row, offP[i] ? offs[i] : ons[i], false);
    lines.append(OutLine{"`endif", "", true});
  }
  QString out = QString("  %1 %2 (\n").arg(module.moduleName,
                                          module.instanceName);
  out += formatLines(lines).join("\n") + "\n";
  out += "  );\n";
  return out;
}

}  // namespace gen
}  // namespace top
