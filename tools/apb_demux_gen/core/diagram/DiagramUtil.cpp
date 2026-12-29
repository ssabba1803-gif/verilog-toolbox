#include "diagram/DiagramInternal.h"

namespace apb_demux {
namespace dgdetail {

QString num(double v) {
  if (qAbs(v - qRound(v)) < 0.001) { return QString::number(qRound(v)); }
  return QString::number(v, 'f', 1);
}

QString esc(const QString& text) {
  QString out = text;
  out.replace(QLatin1Char('&'), QStringLiteral("&amp;"));
  out.replace(QLatin1Char('<'), QStringLiteral("&lt;"));
  out.replace(QLatin1Char('>'), QStringLiteral("&gt;"));
  out.replace(QLatin1Char('"'), QStringLiteral("&quot;"));
  return out;
}

QString textEl(double x, double y, const QString& s, double size,
               const QString& fill, const QString& anchor, bool bold) {
  const QString weight = bold ? QStringLiteral(" font-weight=\"700\"")
                              : QString();
  return QString("<text x=\"%1\" y=\"%2\" font-size=\"%3\" fill=\"%4\" "
                 "text-anchor=\"%5\"%6>%7</text>")
      .arg(num(x), num(y), num(size), fill, anchor, weight, esc(s));
}

QString rectEl(double x, double y, double w, double h, double rx,
               const QString& fill, const QString& stroke, double sw) {
  return QString("<rect x=\"%1\" y=\"%2\" width=\"%3\" height=\"%4\" "
                 "rx=\"%5\" fill=\"%6\" stroke=\"%7\" stroke-width=\"%8\"/>")
      .arg(num(x), num(y), num(w), num(h), num(rx), fill, stroke, num(sw));
}

QString lineEl(double x1, double y1, double x2, double y2,
               const QString& stroke, double sw) {
  return QString("<line x1=\"%1\" y1=\"%2\" x2=\"%3\" y2=\"%4\" "
                 "stroke=\"%5\" stroke-width=\"%6\" stroke-linecap=\"round\"/>")
      .arg(num(x1), num(y1), num(x2), num(y2), stroke, num(sw));
}

// dir=+1 이면 오른쪽(▶), -1 이면 왼쪽(◀)을 가리키는 삼각 화살촉.
QString arrowEl(double tipX, double tipY, double dir, const QString& fill,
               double scale) {
  const double len = 12.0 * scale;
  const double half = 6.0 * scale;
  const double baseX = tipX - dir * len;
  return QString("<polygon points=\"%1,%2 %3,%4 %3,%5\" fill=\"%6\"/>")
      .arg(num(tipX), num(tipY), num(baseX), num(tipY - half),
           num(tipY + half), fill);
}

QString svgOpen(int w, int h) {
  return QString("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%1\" "
                 "height=\"%2\" viewBox=\"0 0 %1 %2\">"
                 "<rect width=\"%1\" height=\"%2\" fill=\"#FFFFFF\"/>"
                 "<g font-family=\"Segoe UI, Malgun Gothic, Arial, "
                 "sans-serif\">")
      .arg(w).arg(h);
}

QString svgClose() { return QStringLiteral("</g></svg>"); }

}  // namespace dgdetail
}  // namespace apb_demux
