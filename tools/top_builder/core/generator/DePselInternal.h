#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "generator/DePselDiagram.h"

namespace top {
namespace dsvg {

constexpr double kW = 960.0;
constexpr double kH = 720.0;
constexpr double kTop = 84.0;
constexpr double kBottom = 664.0;
constexpr double kCenterX = 480.0;
constexpr double kBoxH = 50.0;
constexpr double kSpineW = 200.0;
constexpr double kSideW = 180.0;
constexpr double kLeftX = 78.0;
constexpr double kRightX = 702.0;

struct NodeBox {
  QString id;
  QString title;
  QString sub;
  bool top = false;
  bool spine = false;
  int layer = 0;
  int side = 0;  // 0 = center spine, -1 = left column, +1 = right
  double x = 0.0;
  double y = 0.0;
  double w = kSpineW;
  double h = kBoxH;
};

struct EdgeLine {
  int from = 0;
  int to = 0;
  QString label;
  bool apb = false;
  bool multi = false;
  bool arc = false;
  int fanout = 1;
  int arrow = 0;  // 0 = down, +1 = right, -1 = left
  double x1 = 0.0;
  double y1 = 0.0;
  double x2 = 0.0;
  double y2 = 0.0;
  double c1x = 0.0;
  double c1y = 0.0;
  double c2x = 0.0;
  double c2y = 0.0;
  double laneX = 0.0;
  double lx = 0.0;
  double ly = 0.0;
};

struct Drawn {
  QVector<NodeBox> nodes;
  QVector<EdgeLine> edges;
  QStringList unconnNotes;
};

template <typename T>
QVector<T> depFill(int n, const T& v) {
  QVector<T> out;
  for (int i = 0; i < n; ++i) { out.append(v); }
  return out;
}

template <typename T>
QVector<T> depNew(int n) {
  QVector<T> out;
  for (int i = 0; i < n; ++i) { out.append(T()); }
  return out;
}

Drawn layoutDrawn(const DePselDiagram& dg, const QString& topName);
void placeSpine(Drawn& d);
void placeSide(Drawn& d);
void routeEdges(Drawn& d);

QString num(double v);
double textPx(const QString& text, double fontSize);
void addText(QString& o, double x, double y, const QString& anchor,
             double fs, const QString& fill, bool bold, const QString& s);

}  // namespace dsvg
}  // namespace top
