#include <QString>
#include "generator/DePselInternal.h"
#include "generator/SvgInternal.h"

namespace top {
namespace dsvg {

QString num(double v) {
  const QString s = QString::number(v, 'f', 1);
  if (s.endsWith(QLatin1String(".0"))) { return s.left(s.size() - 2); }
  return s;
}

double textPx(const QString& text, double fontSize) {
  return static_cast<double>(text.size()) * fontSize * 0.62;
}

QString edgeLabelText(const EdgeLine& e) {
  QString s = e.label;
  if (e.multi && e.fanout > 1) {
    s += " ×" + QString::number(e.fanout);
  }
  return s;
}

void addText(QString& o, double x, double y, const QString& anchor,
             double fs, const QString& fill, bool bold, const QString& s,
             bool dim) {
  o += "  <text x=\"" + num(x) + "\" y=\"" + num(y) + "\" fill=\"" + fill
      + "\" font-size=\"" + num(fs) + "\" text-anchor=\"" + anchor + "\"";
  if (bold) { o += " font-weight=\"bold\""; }
  if (dim) { o += " opacity=\"0.18\""; }
  o += " font-family=\"Arial, Helvetica, sans-serif\">"
      + svgdetail::xmlEscape(s) + "</text>\n";
}

}  // namespace dsvg
}  // namespace top
