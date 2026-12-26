#include "generator/CHeaderInternal.h"

namespace apb {
namespace cheader {

QString commentSafe(const QString& raw) {
  QString out;
  for (int i = 0; i < raw.size(); ++i) {
    const QChar c = raw.at(i);
    const bool pair = c == QLatin1Char('*') && i + 1 < raw.size() &&
                      raw.at(i + 1) == QLatin1Char('/');
    if (pair) { out += QStringLiteral("* /"); ++i; continue; }
    const ushort u = c.unicode();
    if (u < 0x20 || u == 0x7F) { out += QLatin1Char(' '); continue; }
    out += c;
  }
  return out;
}

QString c99Prefix(const QString& raw) {
  const QString id = macroIdent(raw);
  if (id.startsWith(QLatin1Char('_'))) {
    return QStringLiteral("M") + id;
  }
  return id;
}

}  // namespace cheader
}  // namespace apb
