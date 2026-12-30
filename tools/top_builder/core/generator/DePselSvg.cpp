#include <algorithm>
#include <QStringList>
#include "generator/DePselInternal.h"

namespace top {
namespace {

using namespace dsvg;

void emitLegend(QString& o, double w) {
  const double x = w - 332.0;
  o += "  <line x1=\"" + num(x) + "\" y1=\"24\" x2=\"" + num(x + 24.0) +
      "\" y2=\"24\" stroke=\"#1D4ED8\" stroke-width=\"2.6\"/>\n";
  addText(o, x + 30.0, 28, "start", 11.5, "#1E40AF", true,
          "DE (데이터 인에이블)");
  o += "  <line x1=\"" + num(x + 178.0) + "\" y1=\"24\" x2=\"" +
      num(x + 202.0) + "\" y2=\"24\" stroke=\"#7C3AED\" stroke-width=\"2.6\" "
      "stroke-dasharray=\"5 4\"/>\n";
  addText(o, x + 208.0, 28, "start", 11.5, "#5B21B6", true,
          "PSEL (제어 선택)");
}

void emitNode(QString& o, const NodeBox& n, bool dim, bool hl) {
  QString fill = "#FFFFFF";
  QString stroke = "#334155";
  double sw = 1.6;
  if (n.top) { fill = "#EEF6FF"; stroke = "#0969DA"; }
  if (n.apbOnly) { fill = "#FAF5FF"; stroke = "#A78BFA"; }
  if (n.zone == 0) { stroke = "#7C3AED"; }
  if (hl) { fill = "#F5F3FF"; stroke = "#7C3AED"; sw = 2.6; }
  const QString opa = dim ? " opacity=\"0.18\"" : "";
  o += "  <rect x=\"" + num(n.x) + "\" y=\"" + num(n.y) + "\" width=\"" +
      num(n.w) + "\" height=\"" + num(n.h) + "\" rx=\"12\" fill=\"" + fill +
      "\" stroke=\"" + stroke + "\" stroke-width=\"" + num(sw) + "\"" + opa +
      "/>\n";
  if (n.zone == 1 && !n.top) {
    o += "  <rect x=\"" + num(n.x + 10.0) + "\" y=\"" + num(n.y - 2.5) +
        "\" width=\"" + num(n.w - 20.0) + "\" height=\"5\" rx=\"2.5\" "
        "fill=\"#1D4ED8\"" + opa + "/>\n";
  }
  const double cx = n.x + n.w / 2.0;
  const double maxW = n.w - 14.0;
  double tfs = 13.5;
  if (textPx(n.title, tfs) > maxW) {
    const double len = std::max(1.0, static_cast<double>(n.title.size()));
    tfs = std::max(8.5, maxW / len / 0.62);
  }
  const double ty = n.y + (n.h >= kBoxH ? 23.0 : 20.0);
  const double sy = n.y + (n.h >= kBoxH ? 41.0 : 37.0);
  addText(o, cx, ty, "middle", tfs, hl ? "#5B21B6" : "#0F172A", true,
          n.title, dim);
  addText(o, cx, sy, "middle", 10.5, "#64748B", false, n.sub, dim);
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
  const bool hasHl = !highlight.isEmpty();
  QString o = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
  o += "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" + num(d.width) +
      "\" height=\"" + num(d.height) + "\" viewBox=\"0 0 " + num(d.width) +
      " " + num(d.height) + "\">\n";
  o += "  <rect width=\"" + num(d.width) + "\" height=\"" + num(d.height) +
      "\" fill=\"#FFFFFF\"/>\n";
  addText(o, 28, 30, "start", 16, "#1F2328", true, "Top: " + topName);
  const QString stats =
      QString("de %1 · PSEL %2 · ×N multi %3 · unconnected %4")
          .arg(dg.deSignals).arg(dg.apbSignals).arg(dg.multiCount)
          .arg(dg.unconnCount);
  addText(o, 28, 50, "start", 11, "#57606A", false, stats);
  emitLegend(o, d.width);
  o += "  <line x1=\"24\" y1=\"64\" x2=\"" + num(d.width - 24.0) +
      "\" y2=\"64\" stroke=\"#E2E8F0\" stroke-width=\"1\"/>\n";
  if (d.splitY > 0.0) {
    o += "  <line x1=\"24\" y1=\"" + num(d.splitY) + "\" x2=\"" +
        num(d.width - 24.0) + "\" y2=\"" + num(d.splitY) +
        "\" stroke=\"#E2E8F0\" stroke-width=\"1\" stroke-dasharray=\"4 4\""
        "/>\n";
    const double capX = d.hasBottomRail ? d.trunkX + 14.0 : 32.0;
    addText(o, capX, d.splitY + 22, "start", 11, "#64748B", false,
            "APB / PSEL 전용 블록 (DE 없음 — 데이터 파이프라인과 분리)");
  }
  emitBusSvg(o, d, highlight);
  for (const EdgeLine& e : d.edges) {
    const bool hl = hasHl && (d.nodes[e.from].id == highlight ||
                              d.nodes[e.to].id == highlight);
    emitEdgeSvg(o, d, e, hasHl && !hl);
  }
  for (const NodeBox& n : d.nodes) {
    const bool hl = hasHl && n.id == highlight;
    emitNode(o, n, hasHl && !hl, hl);
  }
  for (const EdgeLine& e : d.edges) {
    const bool hl = hasHl && (d.nodes[e.from].id == highlight ||
                              d.nodes[e.to].id == highlight);
    emitLabelSvg(o, d, e, hasHl && !hl);
  }
  if (!d.unconnNotes.isEmpty()) {
    addText(o, 28, d.footerY, "start", 11.5, "#B45309", true,
            "unconnected: " + joinedNotes(d.unconnNotes));
  }
  o += "</svg>\n";
  return o;
}

}  // namespace top
