#include <algorithm>
#include <QStringList>
#include "generator/DePselInternal.h"

namespace top {
namespace {

using namespace dsvg;

void emitBox(QString& o, const NodeBox& n, bool hl) {
  const QString fill = n.top ? "#EEF6FF" : (hl ? "#F5F3FF" : "#F8FAFC");
  const QString stroke = n.top ? "#0969DA" : (hl ? "#7C3AED" : "#334155");
  const double sw = hl ? 2.6 : 1.6;
  o += "  <rect x=\"" + num(n.x) + "\" y=\"" + num(n.y) + "\" width=\""
      + num(n.w) + "\" height=\"" + num(n.h) + "\" rx=\"10\" fill=\""
      + fill + "\" stroke=\"" + stroke + "\" stroke-width=\"" + num(sw)
      + "\"/>\n";
  const double cx = n.x + n.w / 2.0;
  const double maxW = n.w - 14.0;
  double tfs = 13.5;
  if (textPx(n.title, tfs) > maxW) {
    const double len = std::max(1.0, static_cast<double>(n.title.size()));
    tfs = std::max(8.5, maxW / len / 0.62);
  }
  addText(o, cx, n.y + 22.0, "middle", tfs,
          hl ? "#5B21B6" : "#0F172A", true, n.title);
  addText(o, cx, n.y + 40.0, "middle", 10.5, "#64748B", false, n.sub);
}

void emitDeEdge(QString& o, const EdgeLine& e, const QString& col) {
  o += "  <path d=\"M " + num(e.x1) + " " + num(e.y1) + " C "
      + num(e.c1x) + " " + num(e.c1y) + ", " + num(e.c2x) + " "
      + num(e.c2y) + ", " + num(e.x2) + " " + num(e.y2)
      + "\" fill=\"none\" stroke=\"" + col + "\" stroke-width=\"1.9\"/>\n";
  o += "  <polygon points=\"" + num(e.x2) + "," + num(e.y2) + " "
      + num(e.x2 - 4.2) + "," + num(e.y2 - 8.5) + " "
      + num(e.x2 + 4.2) + "," + num(e.y2 - 8.5) + "\" fill=\"" + col
      + "\"/>\n";
}

void emitApbEdge(QString& o, const EdgeLine& e, const QString& col) {
  o += "  <path d=\"M " + num(e.x1) + " " + num(e.y1) + " L "
      + num(e.laneX) + " " + num(e.y1) + " L " + num(e.laneX) + " "
      + num(e.y2) + " L " + num(e.x2) + " " + num(e.y2)
      + "\" fill=\"none\" stroke=\"" + col + "\" stroke-width=\"1.9\""
      + " stroke-linejoin=\"round\"/>\n";
  const double a = e.arrow > 0 ? 1.0 : -1.0;
  o += "  <polygon points=\"" + num(e.x2) + "," + num(e.y2) + " "
      + num(e.x2 - 8.5 * a) + "," + num(e.y2 - 4.2) + " "
      + num(e.x2 - 8.5 * a) + "," + num(e.y2 + 4.2) + "\" fill=\""
      + col + "\"/>\n";
}

void emitEdge(QString& o, const EdgeLine& e) {
  const QString col = e.apb ? "#7C3AED" : "#0284C7";
  const QString ink = e.apb ? "#5B21B6" : "#075985";
  if (e.apb) { emitApbEdge(o, e, col); }
  else { emitDeEdge(o, e, col); }
  QString label = e.label;
  if (e.multi) { label += " ×" + QString::number(e.fanout); }
  const double w = std::max(28.0, textPx(label, 11.5) + 12.0);
  const double h = 19.0;
  o += "  <rect x=\"" + num(e.lx - w / 2.0) + "\" y=\"" + num(e.ly - h / 2.0)
      + "\" width=\"" + num(w) + "\" height=\"" + num(h)
      + "\" rx=\"9\" fill=\"#FFFFFF\" stroke=\"" + col
      + "\" stroke-opacity=\"0.55\" stroke-width=\"1\"/>\n";
  addText(o, e.lx, e.ly + 4.1, "middle", 11.5, ink, true, label);
}

QString joinedNotes(const QStringList& notes) {
  QString out;
  for (const QString& n : notes) {
    if (out.size() + n.size() > 110) {
      out += " …";
      break;
    }
    if (!out.isEmpty()) { out += " · "; }
    out += n;
  }
  return out;
}

}  // namespace

QString buildDePselSvg(const QString& topName, const DePselDiagram& dg,
                       const QString& highlight) {
  if (dg.empty()) { return QString(); }
  const Drawn d = layoutDrawn(dg, topName);
  QString o = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
  o += "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"960\" "
       "height=\"720\" viewBox=\"0 0 960 720\">\n";
  o += "  <rect width=\"960\" height=\"720\" fill=\"#FFFFFF\"/>\n";
  addText(o, 28, 30, "start", 16, "#1F2328", true, "Top: " + topName);
  const QString stats =
      QString("de %1 · APB(PSEL) %2 · ×N multi %3 · unconnected %4")
          .arg(dg.deSignals).arg(dg.apbSignals).arg(dg.multiCount)
          .arg(dg.unconnCount);
  addText(o, 28, 50, "start", 11, "#57606A", false, stats);
  o += "  <line x1=\"694\" y1=\"24\" x2=\"720\" y2=\"24\" "
       "stroke=\"#0284C7\" stroke-width=\"2.6\"/>\n";
  addText(o, 726, 28, "start", 12, "#075985", true, "de");
  o += "  <line x1=\"770\" y1=\"24\" x2=\"796\" y2=\"24\" "
       "stroke=\"#7C3AED\" stroke-width=\"2.6\"/>\n";
  addText(o, 802, 28, "start", 12, "#5B21B6", true, "APB (PSEL)");
  for (const EdgeLine& e : d.edges) { emitEdge(o, e); }
  for (const NodeBox& n : d.nodes) {
    emitBox(o, n, !highlight.isEmpty() && n.id == highlight);
  }
  if (!d.unconnNotes.isEmpty()) {
    addText(o, 28, 700, "start", 11.5, "#B45309", true,
            "unconnected: " + joinedNotes(d.unconnNotes));
  }
  o += "</svg>\n";
  return o;
}

}  // namespace top
