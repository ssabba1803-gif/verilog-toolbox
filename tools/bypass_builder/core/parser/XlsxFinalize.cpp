#include "parser/XlsxInternal.h"
#include <QFileInfo>
#include "parser/PortSyntax.h"
#include "parser/TextRules.h"

namespace bypass {
namespace xdetail {
namespace {

QString sanitizeModule(const QString& stem) {
  QString out;
  for (const QChar c : stem) {
    const bool okChar = (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
        (c >= QLatin1Char('a') && c <= QLatin1Char('z')) ||
        (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
        c == QLatin1Char('_');
    out += okChar ? c : QLatin1Char('_');
  }
  if (out.isEmpty()) { return QStringLiteral("dut"); }
  const QChar first = out.at(0);
  if (!first.isLetter() && first != QLatin1Char('_')) {
    out.prepend(QStringLiteral("m_"));
  }
  return out;
}

}  // namespace

QString moduleFromStem(const QString& path) {
  QString stem = QFileInfo(path).completeBaseName();
  static const QStringList suffixes = {
      QStringLiteral("_bypass_template"), QStringLiteral("_bypass_ports"),
      QStringLiteral("_bypass"), QStringLiteral("_ports"),
      QStringLiteral("_template")};
  bool changed = true;
  while (changed) {
    changed = false;
    for (const QString& s : suffixes) {
      if (stem.endsWith(s, Qt::CaseInsensitive) && stem.size() > s.size()) {
        stem = stem.left(stem.size() - s.size());
        changed = true;
      }
    }
  }
  return sanitizeModule(stem);
}

bool finalizeDesign(Design& out, const QString& file,
                    QVector<SourceError>& errors) {
  QStringList portNames;
  for (const BypassPort& p : out.ports) { portNames << p.signal; }
  for (const BypassPort& p : out.ports) {
    if (p.widthKnown) { continue; }
    for (const QString& name : identifiersIn(p.widthExpr)) {
      if (!out.parameters.contains(name)) {
        out.parameters << name;
        out.paramValues.insert(name, 8);
      }
    }
  }
  for (const QString& name : out.parameters) {
    if (portNames.contains(name)) {
      errors.append(excelErr(file, 0, QString(),
          QString("폭 식의 파라미터 '%1'이(가) 포트 이름과 같아 충돌합니다.")
              .arg(name),
          "Bit Depth 폭 식의 파라미터 이름이나 Signal Name을 다르게 바꾸세요."));
    }
  }
  QStringList lines;
  for (const BypassPort& p : out.ports) {
    lines << QString("  ") + portDeclText(p);
  }
  out.portText = lines.join(QStringLiteral(",\n"));
  return errors.isEmpty();
}

}  // namespace xdetail
}  // namespace bypass
