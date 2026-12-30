#include <algorithm>
#include <cmath>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {
namespace {

QRectF centerRect(const QPointF& c, double w, double h) {
  return QRectF(c.x() - w / 2.0, c.y() - h / 2.0, w, h);
}

bool hitsAny(const QRectF& r, const QVector<QRectF>& taken) {
  for (const QRectF& t : taken) {
    if (r.intersects(t)) { return true; }
  }
  return false;
}

QPointF deAnchor(const Drawn& d, const EdgeLine& e) {
  const int n = e.pts.size();
  const QPointF end = e.pts[n - 1];
  if (n >= 6) {
    const QPointF a = e.pts[2];
    const QPointF b = e.pts[3];
    const double dy = a.y() < d.pipeTop ? -11.0 : 11.0;
    return QPointF((a.x() + b.x()) / 2.0, a.y() + dy);
  }
  return QPointF((e.pts.front().x() + end.x()) / 2.0, end.y() - 11.0);
}

QPointF pselAnchor(const EdgeLine& e) {
  const int n = e.pts.size();
  const int from = std::max(1, std::min(e.dropFrom, n - 1));
  int best = from + 1;
  double bestLen = -1.0;
  for (int i = from + 1; i < n; ++i) {
    const QPointF a = e.pts[i - 1];
    const QPointF b = e.pts[i];
    const double len = std::abs(a.x() - b.x()) + std::abs(a.y() - b.y());
    if (len > bestLen) { bestLen = len; best = i; }
  }
  const QPointF a = e.pts[best - 1];
  const QPointF b = e.pts[best];
  if (std::abs(a.x() - b.x()) < 1e-6) {
    return QPointF(a.x(), (a.y() + b.y()) / 2.0);
  }
  return QPointF((a.x() + b.x()) / 2.0, a.y() - 11.0);
}

QPointF anchorOf(const Drawn& d, const EdgeLine& e) {
  if (e.pts.size() < 2) { return QPointF(0.0, 0.0); }
  if (e.apb) { return pselAnchor(e); }
  return deAnchor(d, e);
}

QRectF clampRect(const Drawn& d, const QRectF& r) {
  const double x = std::max(6.0, std::min(d.width - 6.0 - r.width(), r.x()));
  const double y = std::max(78.0, std::min(d.height - 8.0 - r.height(), r.y()));
  return QRectF(x, y, r.width(), r.height());
}

}  // namespace

// 모든 신호 라벨 뒤에 흰 알약(halo)을 깔고, 박스·다른 라벨과 겹치면
// 24px 간격으로 위/아래로 밀어 겹침 0건을 만든다.
void placeLabels(Drawn& d) {
  QVector<QRectF> taken;
  taken.append(QRectF(0.0, 0.0, d.width, 72.0));
  for (const NodeBox& nb : d.nodes) {
    taken.append(QRectF(nb.x - 4.0, nb.y - 4.0,
                        nb.w + 8.0, nb.h + 8.0));
  }
  for (EdgeLine& e : d.edges) {
    const QString text = edgeLabelText(e);
    e.lw = std::max(30.0, textPx(text, kLabelFs) + 14.0);
    e.lh = kLabelH;
    const QPointF c = anchorOf(d, e);
    QRectF chosen = clampRect(d, centerRect(c, e.lw, e.lh));
    for (int k = 0; k < 25; ++k) {
      const double step = static_cast<double>((k + 1) / 2);
      const double dy = (k % 2 == 1 ? 24.0 : -24.0) * step;
      const QRectF r =
          clampRect(d, centerRect(c + QPointF(0.0, dy), e.lw, e.lh));
      if (hitsAny(r, taken)) { continue; }
      chosen = r;
      break;
    }
    e.lx = chosen.center().x();
    e.ly = chosen.center().y();
    taken.append(chosen.adjusted(-2.0, -2.0, 2.0, 2.0));
  }
}

}  // namespace dsvg
}  // namespace top
