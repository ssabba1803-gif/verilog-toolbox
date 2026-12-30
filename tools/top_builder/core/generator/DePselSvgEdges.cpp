#include <QString>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

QString op(bool dim) {
  return dim ? QStringLiteral(" opacity=\"0.18\"") : QString();
}

QString pathD(const QVector<QPointF>& pts, int from, int to) {
  QString d = "M " + num(pts[from].x()) + " " + num(pts[from].y());
  for (int i = from + 1; i <= to; ++i) {
    d += " L " + num(pts[i].x()) + " " + num(pts[i].y());
  }
  return d;
}

QString tri(double x1, double y1, double x2, double y2,
            double x3, double y3) {
  return num(x1) + "," + num(y1) + " " + num(x2) + "," + num(y2) + " " +
      num(x3) + "," + num(y3);
}

void arrowHead(QString& o, const QPointF& p, int dir, const QString& col,
               bool dim) {
  const double x = p.x();
  const double y = p.y();
  QString pts;
  if (dir == 0) {
    pts = tri(x, y, x - 8.5, y - 4.2, x - 8.5, y + 4.2);
  } else if (dir == 1) {
    pts = tri(x, y, x - 4.2, y - 8.5, x + 4.2, y - 8.5);
  } else {
    pts = tri(x, y, x - 4.2, y + 8.5, x + 4.2, y + 8.5);
  }
  o += "  <polygon points=\"" + pts + "\" fill=\"" + col + "\"" + op(dim) +
      "/>\n";
}

}  // namespace

void emitBusSvg(QString& o, const Drawn& d, const QString& hl) {
  if (!d.hasBus) { return; }
  bool full = hl.isEmpty();
  for (const EdgeLine& e : d.edges) {
    if (!e.apb) { continue; }
    if (d.nodes[e.from].id == hl || d.nodes[e.to].id == hl) { full = true; }
  }
  const bool dim = !full;
  o += "  <line x1=\"" + num(d.busX0) + "\" y1=\"" + num(d.busY) +
      "\" x2=\"" + num(d.busX1) + "\" y2=\"" + num(d.busY) +
      "\" stroke=\"#7C3AED\" stroke-width=\"2.8\" stroke-linecap=\"round\"" +
      op(dim) + "/>\n";
  if (!d.hasBottomRail) { return; }
  o += "  <path d=\"M " + num(d.trunkX) + " " + num(d.busY) + " L " +
      num(d.trunkX) + " " + num(d.rowLineY) + " L " + num(d.railEndX) +
      " " + num(d.rowLineY) + "\" fill=\"none\" stroke=\"#7C3AED\" "
      "stroke-width=\"2\" stroke-dasharray=\"6 4\"" + op(dim) + "/>\n";
}

void emitEdgeSvg(QString& o, const Drawn& d, const EdgeLine& e, bool dim) {
  Q_UNUSED(d);
  const int n = e.pts.size();
  if (n < 2) { return; }
  if (!e.apb) {
    o += "  <path d=\"" + pathD(e.pts, 0, n - 1) + "\" fill=\"none\" "
        "stroke=\"#1D4ED8\" stroke-width=\"2\" stroke-linejoin=\"round\" "
        "stroke-linecap=\"round\"" + op(dim) + "/>\n";
    arrowHead(o, e.pts[n - 1], 0, "#1D4ED8", dim);
    return;
  }
  o += "  <path d=\"" + pathD(e.pts, 0, 1) + "\" fill=\"none\" "
      "stroke=\"#7C3AED\" stroke-width=\"2.2\" stroke-linecap=\"round\"" +
      op(dim) + "/>\n";
  const QPointF a = e.pts[n - 1];
  o += "  <path d=\"" + pathD(e.pts, e.dropFrom, n - 1) + "\" fill=\"none\" "
      "stroke=\"#7C3AED\" stroke-width=\"2\" stroke-dasharray=\"6 4\" "
      "stroke-linecap=\"round\" stroke-linejoin=\"round\"" + op(dim) +
      "/>\n";
  arrowHead(o, a, e.arrow, "#7C3AED", dim);
}

void emitLabelSvg(QString& o, const Drawn& d, const EdgeLine& e, bool dim) {
  Q_UNUSED(d);
  const QString col = e.apb ? "#7C3AED" : "#1D4ED8";
  const QString ink = e.apb ? "#5B21B6" : "#1E40AF";
  const double x = e.lx - e.lw / 2.0;
  const double y = e.ly - e.lh / 2.0;
  o += "  <rect x=\"" + num(x) + "\" y=\"" + num(y) + "\" width=\"" +
      num(e.lw) + "\" height=\"" + num(e.lh) + "\" rx=\"9.5\" "
      "fill=\"#FFFFFF\" stroke=\"" + col + "\" stroke-opacity=\"0.55\" "
      "stroke-width=\"1\"" + op(dim) + "/>\n";
  addText(o, e.lx, e.ly + 4.1, "middle", kLabelFs, ink, true,
          edgeLabelText(e), dim);
}

}  // namespace dsvg
}  // namespace top
