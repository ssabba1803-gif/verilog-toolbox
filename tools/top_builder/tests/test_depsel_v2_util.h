#pragma once
#include <algorithm>
#include <cmath>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QVector>
#include "generator/DePselDiagram.h"
#include "generator/DePselInternal.h"
#include "test_util.h"

namespace dsv2 {

using namespace top::dsvg;

inline const NodeBox* nodeOf(const Drawn& d, const QString& id) {
  for (const NodeBox& n : d.nodes) {
    if (n.id == id) { return &n; }
  }
  return nullptr;
}

inline int indexOfNode(const Drawn& d, const QString& id) {
  for (int i = 0; i < d.nodes.size(); ++i) {
    if (d.nodes[i].id == id) { return i; }
  }
  return -1;
}

inline bool axisAligned(const QVector<QPointF>& pts) {
  for (int i = 1; i < pts.size(); ++i) {
    const QPointF a = pts[i - 1];
    const QPointF b = pts[i];
    const bool sameX = std::abs(a.x() - b.x()) < 1e-6;
    const bool sameY = std::abs(a.y() - b.y()) < 1e-6;
    if (!sameX && !sameY) { return false; }
  }
  return true;
}

inline bool segCrossBox(const QPointF& a, const QPointF& b,
                        const NodeBox& n) {
  const double x0 = n.x + 2.0;
  const double x1 = n.x + n.w - 2.0;
  const double y0 = n.y + 2.0;
  const double y1 = n.y + n.h - 2.0;
  const double ax = std::min(a.x(), b.x());
  const double bx = std::max(a.x(), b.x());
  const double ay = std::min(a.y(), b.y());
  const double by = std::max(a.y(), b.y());
  const bool xHit = bx > x0 && ax < x1;
  const bool yHit = by > y0 && ay < y1;
  return xHit && yHit;
}

inline bool edgeCrossesBox(const Drawn& d) {
  for (const EdgeLine& e : d.edges) {
    for (int i = 1; i < e.pts.size(); ++i) {
      for (const NodeBox& n : d.nodes) {
        if (segCrossBox(e.pts[i - 1], e.pts[i], n)) { return true; }
      }
    }
  }
  return false;
}

inline QRectF labelRect(const EdgeLine& e) {
  return QRectF(e.lx - e.lw / 2.0, e.ly - e.lh / 2.0, e.lw, e.lh);
}

inline bool labelsOverlap(const Drawn& d) {
  for (int i = 0; i < d.edges.size(); ++i) {
    for (int j = i + 1; j < d.edges.size(); ++j) {
      if (labelRect(d.edges[i]).intersects(labelRect(d.edges[j]))) {
        return true;
      }
    }
  }
  return false;
}

inline bool labelHitsBox(const Drawn& d) {
  for (const EdgeLine& e : d.edges) {
    const QRectF r = labelRect(e);
    for (const NodeBox& n : d.nodes) {
      const QRectF b(n.x, n.y, n.w, n.h);
      if (r.intersects(b)) { return true; }
    }
  }
  return false;
}

inline int countEdges(const Drawn& d, bool apb) {
  int c = 0;
  for (const EdgeLine& e : d.edges) {
    if (e.apb == apb) { c += 1; }
  }
  return c;
}

}  // namespace dsv2
