#include "generator/SvgInternal.h"

namespace top {
namespace svgdetail {

QString xmlEscape(const QString& text) {
  QString out;
  out.reserve(text.size() + 8);
  for (const QChar c : text) {
    const ushort u = c.unicode();
    if (c == QLatin1Char('&')) { out += QStringLiteral("&amp;"); }
    else if (c == QLatin1Char('<')) { out += QStringLiteral("&lt;"); }
    else if (c == QLatin1Char('>')) { out += QStringLiteral("&gt;"); }
    else if (c == QLatin1Char('"')) { out += QStringLiteral("&quot;"); }
    else if (c == QLatin1Char('\'')) { out += QStringLiteral("&#39;"); }
    else if (u < 0x20 || u == 0xFFFE || u == 0xFFFF) {
      out += QLatin1Char(' ');
    } else { out += c; }
  }
  return out;
}

QString svgRect(int x, int y, int w, int h, const QString& fill,
                const QString& stroke, int rx) {
  return QString("  <rect x=\"%1\" y=\"%2\" width=\"%3\" height=\"%4\" "
                 "rx=\"%5\" fill=\"%6\" stroke=\"%7\" stroke-width=\"1\"/>\n")
      .arg(x).arg(y).arg(w).arg(h).arg(rx).arg(fill, stroke);
}

QString svgText(int x, int y, const QString& text, const QString& fill,
                int size, bool bold, const QString& anchor) {
  const QString weight = bold ? QStringLiteral("bold")
                              : QStringLiteral("normal");
  return QString("  <text x=\"%1\" y=\"%2\" fill=\"%3\" font-size=\"%4\" "
                 "font-weight=\"%5\" text-anchor=\"%6\" "
                 "font-family=\"Malgun Gothic, Segoe UI, Arial, "
                 "sans-serif\">%7</text>\n")
      .arg(x).arg(y).arg(fill).arg(size).arg(weight, anchor,
                                             xmlEscape(text));
}

}  // namespace svgdetail
}  // namespace top
