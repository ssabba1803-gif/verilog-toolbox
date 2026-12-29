#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "generator/DePselDiagram.h"

namespace top {
namespace dsvg {

constexpr double kW = 960.0;
constexpr double kH = 720.0;

struct NodeBox {
  QString id;
  QString title;
  QString sub;
  bool top = false;
  int layer = 0;
  double x = 0.0;
  double y = 0.0;
  double w = 168.0;
  double h = 46.0;
};

struct EdgeLine {
  int from = 0;
  int to = 0;
  QString label;
  bool apb = false;
  bool multi = false;
  int fanout = 1;
  double x1 = 0.0;
  double y1 = 0.0;
  double x2 = 0.0;
  double y2 = 0.0;
  double c1x = 0.0;
  double c2x = 0.0;
};

struct Drawn {
  QVector<NodeBox> nodes;
  QVector<EdgeLine> edges;
  QStringList unconnNotes;
};

Drawn layoutDrawn(const DePselDiagram& dg, const QString& topName);

QString num(double v);
double textPx(const QString& text, double fontSize);
void addText(QString& o, double x, double y, const QString& anchor,
             double fs, const QString& fill, bool bold, const QString& s);

}  // namespace dsvg
}  // namespace top
