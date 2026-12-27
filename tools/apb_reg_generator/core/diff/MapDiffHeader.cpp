#include "diff/MapDiffInternal.h"
#include <QMap>
#include <QStringList>
#include "ErrorHint.h"
#include "generator/CHeaderGenerator.h"
namespace apb {
namespace mapdiff {
namespace {

QMap<QString, QString> parseMacros(const QString& header) {
  QMap<QString, QString> out;
  for (const QString& line : header.split('\n')) {
    const QString t = line.trimmed();
    if (!t.startsWith(QLatin1String("#define "))) { continue; }
    const QString rest = t.mid(8).trimmed();
    const int sp = rest.indexOf(QLatin1Char(' '));
    if (sp <= 0) { out.insert(rest, QString()); continue; }
    out.insert(rest.left(sp).trimmed(), rest.mid(sp + 1).trimmed());
  }
  return out;
}

QString identOf(const QString& name) {
  QString out;
  for (const QChar c : name) {
    out += c.isLetterOrNumber() ? c.toUpper() : QLatin1Char('_');
  }
  return out;
}

bool isGuard(const QString& name) {
  return name.endsWith(QLatin1String("_REGS_H"));
}
void addDetail(DiffSummary& sum, const QString& line) {
  if (sum.headerDetails.size() < 12) { sum.headerDetails << line; }
}
}  // namespace
void finishHeaderImpact(const RtlDesign& oldD, const RtlDesign& newD,
                        const QString& moduleName, QVector<DiffEntry>& entries,
                        DiffSummary& sum) {
  const QMap<QString, QString> a =
      parseMacros(CHeaderGenerator::generate(oldD, moduleName));
  const QMap<QString, QString> b =
      parseMacros(CHeaderGenerator::generate(newD, moduleName));
  QStringList changed;
  for (auto it = b.constBegin(); it != b.constEnd(); ++it) {
    const QString name = it.key();
    if (isGuard(name)) { continue; }
    if (!a.contains(name)) {
      ++sum.headerAdded;
      changed << name;
      addDetail(sum, "+ " + name);
      continue;
    }
    if (a.value(name) == it.value()) { continue; }
    ++sum.headerChanged;
    changed << name;
    addDetail(sum, QString("~ %1: %2 → %3").arg(name, a.value(name),
                                                it.value()));
  }
  for (auto it = a.constBegin(); it != a.constEnd(); ++it) {
    if (b.contains(it.key()) || isGuard(it.key())) { continue; }
    ++sum.headerRemoved;
    changed << it.key();
    addDetail(sum, "- " + it.key());
  }
  sum.headerImpact = !changed.isEmpty();
  for (DiffEntry& e : entries) {
    const QString id = identOf(e.name);
    for (const QString& macro : changed) {
      if (macro.contains(id)) { e.headerImpact = true; }
    }
  }
}

QString validationErrorText(const QVector<ValidationError>& errors,
                            const QString& fileName) {
  if (errors.isEmpty()) { return QString(); }
  const ValidationError& e = errors.first();
  const QString where = QString("%1 · %2 %3").arg(fileName, e.sheet, e.cell);
  QString out = toolbox::formatError(toolbox::targetForApbSheet(e.sheet),
                                     where, e.cause, e.action);
  if (errors.size() > 1) {
    out += QString("\n(같은 파일에 오류가 모두 %1건 있습니다. 맵을 먼저 "
                   "검증해 고쳐 주세요.)").arg(errors.size());
  }
  return out;
}
}  // namespace mapdiff
}  // namespace apb
